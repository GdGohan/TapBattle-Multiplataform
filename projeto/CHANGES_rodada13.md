# Rodada 13 — PacTool, Dump do gamedata, mods em imagens de disco e iOS 3

## PacTool para JavaME / JavaME-M3G

O modo Dump grava textos-fonte (`.bin.txt`, `.cnv.txt`, `.dac.txt` e pastas `.spr`), enquanto os montadores JavaME só consumiam `.pac` pronto.

- `projeto/Tools/pac_tool/` contém o PacTool compilável a partir do `PacBuilder`/`PacExtractor` do jogo, sem Android. CLI: `build`, `pack`, `dump`, `dumpall`, `buildall`, `check`, `list` e `info`. O `build` trabalha numa cópia temporária; códigos de saída: 0 sucesso, 1 erro, 2 uso inválido e 3 divergência de round-trip.
- `projeto/Tools/pac_tool.py` compila `assets/Dump/` em uma vista temporária de `assets/`; sem Dump, mantém o caminho tradicional com `.pac`. Se existir o mesmo pack em `assets/` e `Dump/`, o Dump é a fonte e substitui o `.pac` com aviso.
- `projeto/platforms/javame/preparar_dump.py`, `javame/montar.py` e `javame-m3g/montar.py` passam a suportar os mods com Dump. Mods distribuídos apenas com `.pac` continuam funcionando sem reconstrução.
- O job `javame` do CI compila o `PacTool.jar` e roda `test_pac_tool.py` antes dos montadores.

## Modo Dump PC: extrair e reler `gamedata.pac`

O `gamedata.pac` real tem um CNV parcial de 1 byte, um segmento rotulado `dac` que na verdade é a tabela BIN global consumida por `GameData.binCnv`, e um GDT binário.

- `java/Compiler.java`: `loadSpecial` extrai quando o Dump não existe/está incompleto, compila sempre antes de carregar e recorre ao `.pac` original se o Dump não carregar. A extração usa a resolução normal do PAC do mod ativo/base/assets e remove a cifra `gdgohan` quando aplicável.
- `CnvExtractor` conserva CNV parcial em formato binário; `RealPacBuilder` reconhece `.gdt`. O `BinExtractor` só usa representação textual detalhada quando o arquivo inteiro recompila byte a byte; nos demais casos conserva os bytes em `$RAW`.
- Para o port C, os overrides persistentes em `Tools/overrides/` agora espelham a extração Java: GDT gera `.gdt.txt` e mantém `.gdt` bruto; o segmento DAC global de `gamedata.pac` passa pelo `BinExtractor` e gera `.dac.txt` com fallback `$RAW` lossless. O DAC é BIN global, não uma animação.
- Reprodução do crash: `Compiler_new()` não inicializava o estado herdado de `GameData`; `GameData_InitFromFolder` tentava gravar em `self->data == NULL` no primeiro CNV. `Tools/overrides/Compiler.c/functions/Compiler_new.c` agora inicializa `GameData` e depois `Compiler`, preservando a correção na regeneração J2C.
- Corrigidos também `BinBuilder_writeShortLE/IntLE/ShortBE`: o wrapper C espera `byte[]`, não escalares. A fonte Java usa `ByteArrayOutputStream` e arrays de bytes; a regressão testa conteúdo e endianness.

Com o PAC anexado (370.460 bytes), o Dump PC gerou `000.cnv` (1 B), `000.dac` (85.457 B) e `000.gdt` (284.952 B). Cada segmento foi comparado com a respectiva fatia original e ficou byte-idêntico. O executável host x64 com ASan passou `HOST_TEST_COMPILER_INIT`; com `Dump=true`, terminou o quadro 0 com código 0 e sem relatório de ASan. Uma execução posterior também carregou a pasta Dump já existente sem fallback/crash. A pasta de reprodução não continha `text00.pac` nem `DebugMode.sav`, portanto isso valida extração/leitura e a inicialização/quadro 0, não uma partida completa.

## JavaME: DAC TFM

`Tools/tcb_char.py` agora aceita campos TIME/SE expandidos (`0xFF` + `u16`) somente quando `allow_expanded=True`; `platforms/javame/recursos.py` habilita essa opção para `stage()` e `fighter()`. O conversor Mugen mantém a recusa padrão. `test_tcb_char.py` cobre cenário e personagem com DAC TFM sintético (incluindo 131 ANOs no caso de personagem). A confirmação final do build com os assets reais completos do GodChapter depende do job `javame` do CI.

## Variantes de imagem de disco com mod

Os jobs `ps2-iso` e `dreamcast-cdi` continuam gerando a imagem base. Para cada pasta `assets/Mods/<id>/assets` do pacote lowmem, agora criam também uma ISO PS2 ou CDI Dreamcast pré-mesclada: os arquivos do mod substituem os de mesmo caminho da base, os arquivos base sem substituição permanecem, e a pasta `Mods/` é removida daquela imagem específica. Os arquivos por mod são agrupados nos artefatos `TCB-PS2-ISO-Mods-<gl>` e `TCB-Dreamcast-CDI-Mods-<gl>`; o sufixo do arquivo identifica o mod e inclui hash para evitar colisão de nomes. Isso é uma variante pré-selecionada, no estilo dos JARs `-mod` do JavaME, sem depender do seletor de mods em runtime.

O workflow passou pelo parser YAML e `bash -n` nos jobs de ingestão, conversão de assets, ISO PS2 e CDI Dreamcast. Uma fixture sintética confirmou o overlay: o arquivo modificado substitui o da base, arquivos exclusivos da base continuam presentes e `Mods/` não fica duplicado no ISO pré-mesclado. Não foi possível executar aqui os SDKs/empacotadores de PS2 e Dreamcast nem testar as imagens num emulador/hardware.

## iOS 3 (armv7): `_memset_pattern16`

O clang pode converter loops em chamadas a `memset_pattern16`, que o `libsystem_platform.tbd` usado não declara. `projeto/platforms/ios3/build.sh` acrescenta `_memset_pattern16` ao stub, e `ios3_main.m` contém implementação de reserva. O link ainda precisa ser confirmado pelo job `ios3` no CI (não há SDK/Mac neste ambiente).

## Atualização 08/12: erro `$info` e Dump nos perfis de mods

O novo traceback em `tcb_char.read_table` tentava usar `$inf` (o início do marcador textual `$info`) como offset do HDAT 4. `read_table` agora valida índice, cabeçalho e limites antes de desempacotar; detecta Dump textual ou `$info` no slot do HDAT e retorna um erro explicativo, em vez de `struct.error` com offset gigante. O marcador em um BIN indica que a fonte do modo Dump não foi compilada antes de ser lida como `.bin`; não há asset real do mod no ambiente para confirmar em qual etapa ele entrou sem compilação.

O preparador JavaME agora também procura `Mods/<id>/Dump/` ao lado de `assets/`, compila as fontes com PacTool e deixa o PAC resultante substituir o PAC-placeholder de mesmo nome, sem diferenciar maiúsculas/minúsculas. No runtime C, `ModLoader_dataDir` usa a raiz do mod quando `Dump/` e `assets/` são irmãs; o redirecionamento ainda encontra os recursos em `assets/`. `Config/` usa o arquivo do mod se existir, depois o de `assets/` e, por fim, a base. Assim, `Config/Dump.sav` da base pode manter `Dump=true` quando o mod não traz uma cópia.

O Dump segue os extratores Java: BIN/CNV/DAC compatíveis geram `.txt`; mídia continua PNG/WAV/MP4/WebP e os tipos sem extrator textual Java, como DB/DAT, permanecem brutos. GDT gera `.gdt.txt` e também conserva `.gdt`. No `gamedata.pac`, o DAC global agora gera `.dac.txt` via BinExtractor, usando `$RAW` se a forma detalhada não recompilar byte a byte. Perfis JavaME/lowmem/web compilam os Dumps para `.pac` antes de empacotar.

`projeto/Tools/prepare_dump_tree.py` compila os Dumps da base e de cada mod em uma cópia de trabalho, remove as pastas-fonte da vista de conversão e faz o `.pac` gerado substituir o de mesmo nome. Suporta `assets/Dump/<pack>/`, `Mods/<id>/assets/Dump/<pack>/` e `Mods/<id>/Dump/<pack>/`. `assets-convert` agora constrói o PacTool e executa essa preparação antes de `tcb_convert_assets.py` nos perfis PSP, lowmem e web; assim os artefatos `TCB-assets-*` e `TCB-mods-*` recebem pacotes compilados e convertidos. O artefato PC permanece com o Dump-fonte. A normalização de entrada também aceita base com apenas `Dump/gamedata/`, sem `gamedata.pac` pronto.

## Atualização 08/12: falso negativo de `$ANO_` e extração DAC no port C

O erro reportado (`DAC sem $ANO_` apesar de o marcador existir no arquivo) foi rastreado a `PacBuilder_descobrirAnoCount`, cujo matcher no port C ainda era `J2C_TODO("matcher")` e retornava zero. O override persistente agora procura literalmente `$ANO_` e lê os dígitos decimais seguintes. A migração do formato legado também conta os marcadores diretamente. Os parsers DAC moderno e legado reconhecem cabeçalhos `$ANO_N`/`$MPT_N` sem depender de regex e removem BOM inicial.

O caminho do extrator C também foi completado: `Printer` escreve no `OutputStream` e implementa formatação de `%d`/`%s` e indentação; `DacExtractor_fixedToPixels` converte valores 16.16; o resultado textual segue o nome `<índice>.dac.txt`. O DAC global de `gamedata.pac` é encaminhado ao `BinExtractor`, igual ao Java. O GDT C grava `.gdt.txt` por `FileOutputStream` e o override do parser substitui os TODOs de `StringBuilder.append`; o `.gdt` original também é preservado.

Foi adicionado `HOST_TEST_DAC_DUMP`, que chama `DacExtractor_process` com um DAC sintético e verifica que `000.dac.txt` contém `DAC_ACT_` e `$ANO_0`; o CI executa esse modo. `test_pc_dac_dump.py` compila e exercita o dispatch do DAC global e GDT, verifica a escrita de `000.gdt.txt` e cobre a contagem e a saída `.dac.txt`.

## Atualização 08/12: Linux ARM, overrides idempotentes e Nintendo DS na GPU

O perfil Linux ARM passou a compilar e linkar. O AArch64 gerou `build-arm/tapbattle.aarch64` (3,0 MB) e o armhf gerou `build-arm/tapbattle.armhf` (2,0 MB). A versão simbólica mais alta é `GLIBC_2.38`, da toolchain do Ubuntu 24.04 usada aqui; no CI, com Debian bullseye, o mesmo código sai em 2.31. O primeiro erro do build não era do port: `MenuKit.c` definia `mk_grad` quatro vezes, porque o helper morava dentro do override de `MenuKit_pressable` e cada regeneração o inseria de novo.

A causa valia para os casos que apareceram em seguida (`NetFile.c`, `Stereo.c`, `WifiSearch.c`): o divisor de funções de `Tools/c_funcs.py` não reconhecia função escrita em uma linha nem assinatura com comentário depois da `{`, então `port_overrides.py` não via a função já aplicada e duplicava o bloco. O divisor agora trata os dois formatos. Em `Tools/port_overrides.py`, a aplicação ficou idempotente: comentário de cabeçalho repetido é descartado, definição idêntica à que já existe não é inserida, auxiliares e protótipos só entram se faltarem, preâmbulos (`extern`/variáveis antes da função) vão uma vez para o topo e `replace` não faz nada quando o texto antigo é prefixo do novo. Os overrides que traziam mais de uma função foram separados com o novo `Tools/split_override_functions.py`: `mk_grad` em `MenuKit.c/functions/mk_grad.c`, `wifi_btn_click`, `wifi_back` e `wifi_finish` em arquivos próprios.

O `PORT_C` entregue ficou sem as duplicatas: 25 arquivos alterados, 276 linhas removidas e nenhuma adicionada, sem nenhum nome repetido (antes eram quatro cópias de `mk_grad`, de `NetFile_netAvailable`/`netCancel`/`netState`, de sete funções de `Stereo` e de cinco de `WifiSearch`).

No Nintendo DS o jogo passou a desenhar no motor 3D do ARM9, no lugar do rasterizador por software. `projeto/platforms/nds/gles_nds.c` implementa o `GLBackend` (`gles_backend_nds()`) e `nds_hw.c` é o único arquivo que inclui `<nds.h>`; a API entre os dois fica em `nds_hw.h`. O quadro de 480x272 vai como triângulos em lotes de 96 e o motor escala para 256x145 na tela de cima, com 23 px de barra em cima e embaixo. Como o console não tem scissor, `nds_hw_view` troca a projeção para o retângulo recortado e põe o viewport do mesmo tamanho; a transparência vai por `POLY_ALPHA`, já que o motor não tem alfa por vértice; e as texturas ficam na VRAM como `GL_RGB256` (8 bpp com paleta A1B5G5R5, 1 byte por texel), com os bancos B/C/D para textura e E para paletas. Sem paleta a textura vai em `GL_RGBA`; sem VRAM livre ela não é criada e o objeto sai sem textura, em vez de derrubar o jogo. O `videoGL` não tem `glClear`, então a limpeza é feita com dois triângulos opacos.

A RAM caiu junto: o `.bss` do binário passou de 1.151 KB para 336 KB. O quadro por software (510 KB) saiu do build — `nds_soft_stub.c` guarda só `gs_w`/`gs_h` = 480x272 para o boot —, o cache de texturas foi de 1536 KB para 384 KB (`TCB_TEXCACHE_KB`), o lote de vértices do `gles_core.c` passou a ser ajustável (`#ifndef MAX_BATCH`, 1024 no DS) e o driver de teste da câmera (300 KB de quadro) ficou fora com `TCB_NO_CAMTEST`. `gles_core.c` define `glGenTextures`, `glBindTexture`, `glTexImage2D` e `glDeleteTextures` com os mesmos nomes do `videoGL`; o Makefile do NDS renomeia essas quatro só nas fontes do jogo (`GLREN`) e `nds_hw.c` continua chamando as do libnds.

O job `nds` entrou no `build.yml` (`container: devkitpro/devkitarm:latest`, `dkp-pacman --needed libnds calico`, `make -C projeto/platforms/nds`, artefato `TCB-NDS`). A linha do DS em `platforms/CONSOLES.md` foi atualizada e `platforms/nds/README.md` documenta a montagem.

## Validações executadas

- `python3 projeto/Tools/pac_tool/build.py` e `test_pac_tool.py`: passaram; `test_tcb_char.py`, `test_convert_assets.py` e as 14 regressões J2C também passaram.
- `test_prepare_dump_tree.py`: passou com fixtures de base Dump-only, PAC antigo substituído pelo Dump, mods lowmem/web e formato `Mods/<id>/Dump/`; os perfis lowmem e web mantiveram os BINs compilados e sem pastas Dump. `test_tcb_char.py` passou com a validação do cabeçalho HDAT habilitada.
- `test_javame_prepare_dump.py`: passou para `Mods/<id>/Dump/` e `Mods/<id>/assets/Dump/`; confirmou compilação do marcador `BIN_CNV_`, substituição do PAC-placeholder e leitura com `tcb_char.read_table`. `test_prepare_dump_tree.py` também passou para os mods lowmem/web. São fixtures sintéticas, não os assets reais do usuário.
- `ModLoader.c` passou por `cc -fsyntax-only` com o compilador nativo. O build host completo `-m32` não rodou porque o GCC deste sandbox não oferece multilib.
- `test_pc_dac_dump.py`, `test_pac_tool.py`, `test_prepare_dump_tree.py`, `test_tcb_char.py` e `test_convert_assets.py`: passaram nesta continuação. Build host nativo AArch64 compilou; `HOST_TEST_DAC_DUMP=1` e `HOST_TEST_COMPILER_INIT=1` passaram. O teste de extração percorreu `DacExtractor_process` e confirmou o `.dac.txt` no disco.
- Parser YAML + `bash -n` dos jobs `assets`, `assets-convert`, `ps2-iso` e `dreamcast-cdi`: passaram; a detecção de entrada somente `Dump/gamedata/` também foi exercitada.
- Compilação JavaME e JavaME-M3G sem assets passou (`javac --release 8`; montadores em modo `--so-codigo`).
- O PacTool executado diretamente no PAC real passou `check` com round-trip byte a byte idêntico; `list` reportou os três segmentos e tamanhos esperados.
- `regen_port.py --out /tmp/regen-final` passou e confirmou os overrides de inicialização de `Compiler`, extração bruta C de GDT/DAC e arrays de bytes do `BinBuilder`.
- Harness host x64/ASan: `HOST_TEST_COMPILER_INIT: PASS`; inicialização do jogo com o Dump do PAC real: código de saída 0, quadro 0, sem ASan.
- `git diff --check`: passou na verificação final antes da montagem do ZIP.

- Regeneração limpa dos overrides em `/tmp/g3`: a primeira aplicação alterou 84 arquivos; a segunda e a terceira não alteraram nenhum.
- `sh Tools/build_port.sh --check`: 648 arquivos, 643 sem erro; os 5 restantes compilam com `-I PSP/android_psp_compat/{src,third_party}`, que o script não passa.
- `PORT_C` final conferido no ZIP montado: `mk_grad` e as funções de `NetFile`, `Stereo` e `WifiSearch` com uma definição cada.
- Linux ARM: AArch64 linkou (`readelf` = ELF 64-bit LSB ARM aarch64, símbolo mais alto `GLIBC_2.38`, 3,0 MB); armhf linkou (2,0 MB). Os dois saíram com o SDL2 2.30.9 compilado localmente.
- Nintendo DS: `make -C projeto/platforms/nds` com devkitARM 16.1.0 + libnds + calico gerou `tapbattle.nds` (1,37 MB); `ndstool -i` lê o cabeçalho e `arm-none-eabi-size` mostra `.bss` = 336.144 bytes (antes 1.151.312).
- `build.yml` passou pelo parser YAML e o job `nds` aparece na lista de jobs.

## Pendências e ressalvas

- O comparador de port completo ainda reporta drift J2C: 46 funções divergentes e diferenças fora de funções em 30 arquivos entre `PORT_C` e uma regeneração feita com o tradutor atual. Os overrides específicos desta rodada passaram em geração limpa, mas o passo estrito do job host continua sendo uma pendência do port inteiro.
- O host deste sandbox usa GCC AArch64 e não dispõe de multilib; a compilação oficial PC `-m32` não pôde ser executada aqui. O teste nativo AArch64 não substitui o build 32-bit oficial.
- Os PAC/DAC originais do usuário não estão disponíveis no workspace atual. O teste sintético confirma a geração do arquivo, mas o crash exato relatado e a leitura de uma partida completa com os mods/arquivos reais ainda precisam de validação no Windows/PC do usuário. A reprodução anterior do PAC real também não tinha `text00.pac` e não cobria uma partida completa/tabela de texto.
- Falta confirmação do build com os assets reais completos do GodChapter, teste do modo Dump num Android físico, execução do job de link iOS 3 e geração/teste real dos ISOs/CDIs com os SDKs e assets de console.
- Nada foi commitado ou enviado ao Git remoto.
- O Nintendo DS não foi executado em emulador nem em hardware aqui: a orientação da projeção e o `t = 0` das texturas do videoGL só se confirmam no melonDS (modo DSi, com `sd:/TapBattle/`) ou no aparelho. O DS original (4 MB) continua fora; o jogo precisa do modo DSi.

## Atualização 08/12: BIN textual no JavaME e round-trip textual C

O CI JavaME falhava quando um Dump armazenava `BIN_CNV_` em arquivo `.bin`, embora o PacBuilder Java de referência só compile fontes `.bin.txt`. `Tools/pac_tool.py` agora detecta esse cabeçalho também em `.bin` e renomeia uma cópia na árvore temporária para `.bin.txt` antes de chamar `buildall`; os arquivos-fonte originais não são alterados. O teste `test_javame_prepare_dump.py` passou para os dois sufixos e para Dumps na raiz do mod ou sob `assets/`, inclusive substituição do PAC-placeholder.

A comparação com `java/extractor/BinExtractor.java` e `java/builder/BinBuilder.java` revelou que a tradução J2C usava `ByteArrayOutputStream_writeArray(pointer)` onde o Java chama `write(int)`, em `$RAW`, em escapes `\\xHH` e em `$DEF_BACKGROUND`. Os overrides persistentes de `BinBuilder.c` agora usam `ByteArrayOutputStream_writeByte`; `BinExtractor_writeVerifiedBlock` gera o bloco detalhado em `tmpfile()` e só o emite após validar que recompila byte a byte. `quoteText` escreve escapes `\\xHH` para preservar os bytes sem depender do charset do host (saída lossless, mas menos legível que UTF-8/SJIS). `gcc -fsyntax-only` e `test_pc_dac_dump.py` passaram anteriormente, e o teste JavaME focado passou novamente nesta validação.

A ROM presente em `platforms/nds/tapbattle.nds` tem 1.373.184 bytes; `ndstool -i` confirmou cabeçalho DSi enhanced e banner Tap Battle. O executável `arm-none-eabi-size` não encontrou o caminho ELF esperado nesta checagem, portanto o valor de `.bss` citado acima refere-se ao build validado anteriormente, não a uma medição refeita após os últimos ajustes. Ruby/PyYAML e metadados Git não estão disponíveis na raiz deste sandbox, então o parser YAML e `git diff --check` não puderam ser repetidos nesta continuação. O rebuild final do NDS foi concluído antes desta checagem, mas não houve rerun do CI remoto nem teste com os assets completos do GodChapter.
