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
- Para o port C, `PacExtractor_processEntryWithIndex` tem override persistente em `Tools/overrides/PacExtractor.c`: grava GDT e o segmento DAC especial de `gamedata.pac` como bytes originais. O DAC é BIN global, não um DAC de animação. O PacTool/Java mantém seus extratores Java normais.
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

`projeto/Tools/prepare_dump_tree.py` compila os Dumps da base e de cada mod em uma cópia de trabalho, remove as pastas-fonte da vista de conversão e faz o `.pac` gerado substituir o de mesmo nome. Suporta `assets/Dump/<pack>/`, `Mods/<id>/assets/Dump/<pack>/` e `Mods/<id>/Dump/<pack>/`. `assets-convert` agora constrói o PacTool e executa essa preparação antes de `tcb_convert_assets.py` nos perfis PSP, lowmem e web; assim os artefatos `TCB-assets-*` e `TCB-mods-*` recebem pacotes compilados e convertidos. O artefato PC permanece com o Dump-fonte. A normalização de entrada também aceita base com apenas `Dump/gamedata/`, sem `gamedata.pac` pronto.

## Atualização 08/12: falso negativo de `$ANO_` e extração DAC no port C

O erro reportado (`DAC sem $ANO_` apesar de o marcador existir no arquivo) foi rastreado a `PacBuilder_descobrirAnoCount`, cujo matcher no port C ainda era `J2C_TODO("matcher")` e retornava zero. O override persistente agora procura literalmente `$ANO_` e lê os dígitos decimais seguintes. A migração do formato legado também conta os marcadores diretamente. Os parsers DAC moderno e legado reconhecem cabeçalhos `$ANO_N`/`$MPT_N` sem depender de regex e removem BOM inicial.

O caminho do extrator C também foi completado: `Printer` escreve no `OutputStream` e implementa formatação de `%d`/`%s` e indentação; `DacExtractor_fixedToPixels` converte valores 16.16; o resultado textual segue o nome `<índice>.dac.txt`. O segmento rotulado `dac` de `gamedata.pac` permanece tratado como tabela BIN global em bytes, não como animação DAC.

Foi adicionado `HOST_TEST_DAC_DUMP`, que chama `DacExtractor_process` com um DAC sintético e verifica que `000.dac.txt` contém `DAC_ACT_` e `$ANO_0`; o CI executa esse modo. O teste Python `test_pc_dac_dump.py` também verifica a contagem C, a escrita formatada e o caminho `.dac.txt`.

## Validações executadas

- `python3 projeto/Tools/pac_tool/build.py` e `test_pac_tool.py`: passaram; `test_tcb_char.py`, `test_convert_assets.py` e as 14 regressões J2C também passaram.
- `test_prepare_dump_tree.py`: passou com fixtures de base Dump-only, PAC antigo substituído pelo Dump, mods lowmem/web e formato `Mods/<id>/Dump/`; os perfis lowmem e web mantiveram os BINs compilados e sem pastas Dump. `test_tcb_char.py` passou com a validação do cabeçalho HDAT habilitada.
- `test_pc_dac_dump.py`, `test_pac_tool.py`, `test_prepare_dump_tree.py`, `test_tcb_char.py` e `test_convert_assets.py`: passaram nesta continuação. Build host nativo AArch64 compilou; `HOST_TEST_DAC_DUMP=1` e `HOST_TEST_COMPILER_INIT=1` passaram. O teste de extração percorreu `DacExtractor_process` e confirmou o `.dac.txt` no disco.
- Parser YAML + `bash -n` dos jobs `assets`, `assets-convert`, `ps2-iso` e `dreamcast-cdi`: passaram; a detecção de entrada somente `Dump/gamedata/` também foi exercitada.
- Compilação JavaME e JavaME-M3G sem assets passou (`javac --release 8`; montadores em modo `--so-codigo`).
- O PacTool executado diretamente no PAC real passou `check` com round-trip byte a byte idêntico; `list` reportou os três segmentos e tamanhos esperados.
- `regen_port.py --out /tmp/regen-final` passou e confirmou os overrides de inicialização de `Compiler`, extração bruta C de GDT/DAC e arrays de bytes do `BinBuilder`.
- Harness host x64/ASan: `HOST_TEST_COMPILER_INIT: PASS`; inicialização do jogo com o Dump do PAC real: código de saída 0, quadro 0, sem ASan.
- `git diff --check`: passou na verificação final antes da montagem do ZIP.

## Pendências e ressalvas

- O comparador de port completo ainda reporta drift J2C: 46 funções divergentes e diferenças fora de funções em 30 arquivos entre `PORT_C` e uma regeneração feita com o tradutor atual. Os overrides específicos desta rodada passaram em geração limpa, mas o passo estrito do job host continua sendo uma pendência do port inteiro.
- O host deste sandbox usa GCC AArch64 e não dispõe de multilib; a compilação oficial PC `-m32` não pôde ser executada aqui. O teste nativo AArch64 não substitui o build 32-bit oficial.
- Os PAC/DAC originais do usuário não estão disponíveis no workspace atual. O teste sintético confirma a geração do arquivo, mas o crash exato relatado e a leitura de uma partida completa com os mods/arquivos reais ainda precisam de validação no Windows/PC do usuário. A reprodução anterior do PAC real também não tinha `text00.pac` e não cobria uma partida completa/tabela de texto.
- Falta confirmação do build com os assets reais completos do GodChapter, teste do modo Dump num Android físico, execução do job de link iOS 3 e geração/teste real dos ISOs/CDIs com os SDKs e assets de console.
- Nada foi commitado ou enviado ao Git remoto.
