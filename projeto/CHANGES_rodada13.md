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

O workflow passou pelo parser YAML e `bash -n` nos jobs de ISO/CDI. Uma fixture sintética confirmou o overlay: o arquivo modificado substitui o da base, arquivos exclusivos da base continuam presentes e `Mods/` não fica duplicado no ISO pré-mesclado. Não foi possível executar aqui os SDKs/empacotadores de PS2 e Dreamcast nem testar as imagens num emulador/hardware.

## iOS 3 (armv7): `_memset_pattern16`

O clang pode converter loops em chamadas a `memset_pattern16`, que o `libsystem_platform.tbd` usado não declara. `projeto/platforms/ios3/build.sh` acrescenta `_memset_pattern16` ao stub, e `ios3_main.m` contém implementação de reserva. O link ainda precisa ser confirmado pelo job `ios3` no CI (não há SDK/Mac neste ambiente).

## Validações executadas

- `python3 projeto/Tools/pac_tool/build.py` e `test_pac_tool.py`: passaram; `test_tcb_char.py`, `test_convert_assets.py` e as 14 regressões J2C também passaram.
- Compilação JavaME e JavaME-M3G sem assets passou (`javac --release 8`; montadores em modo `--so-codigo`).
- O PacTool executado diretamente no PAC real passou `check` com round-trip byte a byte idêntico; `list` reportou os três segmentos e tamanhos esperados.
- `regen_port.py --out /tmp/regen-final` passou e confirmou os overrides de inicialização de `Compiler`, extração bruta C de GDT/DAC e arrays de bytes do `BinBuilder`.
- Harness host x64/ASan: `HOST_TEST_COMPILER_INIT: PASS`; inicialização do jogo com o Dump do PAC real: código de saída 0, quadro 0, sem ASan.
- `git diff --check`: passou na verificação final antes da montagem do ZIP.

## Pendências e ressalvas

- O comparador de port completo ainda reporta drift J2C: 46 funções divergentes e diferenças fora de funções em 30 arquivos entre `PORT_C` e uma regeneração feita com o tradutor atual. Os overrides específicos desta rodada passaram em geração limpa, mas o passo estrito do job host continua sendo uma pendência do port inteiro.
- Falta confirmação do build com os assets reais completos do GodChapter, teste do modo Dump num Android físico, execução do job de link iOS 3 e geração/teste real dos ISOs/CDIs com os SDKs e assets de console.
- A reprodução PC com o PAC real não tinha `text00.pac`; não valida uma partida completa nem a tabela de texto.
- Nada foi commitado ou enviado ao Git remoto.
