# Rodada 13 — PacTool, Dump do gamedata e link do iOS 3

## PacTool: o PacBuilder do jogo como ferramenta (JavaME / JavaME-M3G)

O modo Dump do jogo grava texto-fonte (`.bin.txt`/`.cnv.txt`/`.dac.txt`, pastas `.spr/*.bin.txt`) que o `PacBuilder`
compila para binário antes de empacotar. Os montadores JavaME só sabiam ler `.pac` pronto, então um mod distribuído com
a pasta `Dump/` não montava.

- `projeto/Tools/pac_tool/src/PacTool.java` — CLI (`tcb.pactool`): `build`, `pack`, `dump`, `dumpall`, `buildall`,
  `check`, `list`, `info`. `build` compila numa cópia temporária (a pasta do mod não é sujada); códigos de saída
  0 ok / 1 erro / 2 uso / 3 round-trip divergente.
- `projeto/Tools/pac_tool/build.py` — compila o `PacTool.jar` com javac (`--release 8`) a partir de `java/builder`,
  `java/builder/bin`, `java/builder/dac`, `java/util`, `java/ExtractBinChar`, `java/Extras`, `java/extractor`,
  `java/legacy` e `java/DumpMigrator.java`, com stubs só para o que é do app (`GameData.isZip`, `LogUtil`, `Utility`,
  `DbExtractor` sem Apache POI — grava `NN.db` cru — e `BitmapFactory` com as dimensões de webp/png).
  Não há lógica duplicada: o jar gera o mesmo binário que o jogo.
- `projeto/Tools/pac_tool.py` — invólucro Python: `find_jar` (`--pac-tool`/`$PAC_TOOL`/jar do repositório), `run`,
  `build_all`, `dump_pac`, `check_pac` e `prepare_assets`, que compila `assets/Dump/` em `.pac` e devolve uma vista
  temporária de `assets/` (hardlink/cópia, o Dump sai) com `cleanup()`; sem Dump devolve a própria pasta. Só empacota
  Dump já binário quando não há jar (`pack_dump_fallback`); com texto e sem jar, erro com instrução de compilação.
- `projeto/platforms/javame/preparar_dump.py` — reescrito para o PacTool (`--pac-tool`): `Mods/<id>/assets/Dump/...`
  vira `--output-root/<id>/*.pac`, pronto para o `--mod-assets`; um mod com erro agora faz o script sair com 1
  (antes ele seguia em frente e o CI passava com o mod quebrado).
- Mods só com `.pac` continuam sem precisar do jar (`prepare_assets` sem `Dump/` devolve a pasta); se `assets/` e `Dump/`
  tiverem o mesmo pack, o Dump vence com aviso (regra do jogo) — antes o `preparar_dump.py` dava erro.
- `projeto/platforms/javame/montar.py` e `projeto/platforms/javame-m3g/montar.py` — opção `--pac-tool` e
  `prepare_assets` antes de gerar os recursos (base e mod passam pelo mesmo caminho).
- `.github/workflows/build.yml` (job `javame`): compila o jar e roda `projeto/Tools/test_pac_tool.py` antes dos montadores.
- `.gitignore`: `projeto/Tools/pac_tool/build/` (o jar é gerado, não versionado).
- Documentação: `projeto/Tools/pac_tool/README.md`, `projeto/platforms/javame/README.md`,
  `projeto/platforms/javame-m3g/README.md` e `README.md`.

## Modo Dump: extrair e reler o gamedata.pac

O `gamedata.pac` tem um `cnv` vazio e um "dac" que na verdade é um BIN (`$COUNT` + `$HDAT_i { $COL, $ROW, $SZ }`).
Dois defeitos no caminho Dump → build → jogo:

- `java/Compiler.java` — `loadSpecial` compilava o Dump **só** quando a pasta já existia; na primeira execução (pasta
  recém-extraída) o `InitFromFolder` lia só `.txt` e gamedata/text00 abriam com as tabelas vazias. Agora o
  `PacBuilder.build` roda **sempre**, e se o Dump não carregar o jogo lê o `.pac` original (fallback).
  `waitForExtraction` passou a esperar a pasta `Dump/<pac>` ficar com arquivos (antes esperava o `.pac`, que não é
  reescrito quando a extração vem de ZIP/mod, e dava 5 s de espera à toa). A correção adicional detecta pasta vazia ou
  incompleta, extrai pelo leitor comum `GameData.readPacBytes` (resolução mod/base/assets e cifra `gdgohan`) e tenta o
  fallback ao PAC original também se a extração/build lançar exceção.
- PAC real anexado pelo usuário (370.460 bytes): contém `cnv` de 1 byte, `dac` de 85.457 bytes e `gdt` de 284.952
  bytes. `CnvExtractor` agora preserva como `.cnv` binário qualquer CNV cujo tamanho não seja múltiplo de 9 (não cria
  texto vazio); `RealPacBuilder` reconhece `.gdt` como segmento GDT, em vez de descartar esse arquivo. O teste sintético
  reproduz CNV parcial + DAC + GDT. `check`, `dump` e `build` com o PAC real passaram e o round-trip foi idêntico byte a
  byte; os três segmentos e seus tamanhos foram preservados. `CnvExtractor.c/.h` e `RealPacBuilder.c/.h` foram
  sincronizados com a regeneração J2C.
- `java/extractor/BinExtractor.java` — o texto detalhado agora é conferido **no arquivo inteiro**
  (`BinBuilder.build(texto)` byte a byte), não só bloco a bloco: um BIN com folga entre os HDATs podia reproduzir cada
  bloco e mesmo assim mudar os offsets. Se não bater, o arquivo sai todo em `$RAW` (identidade). Se nem o `$RAW` voltar
  (tabela de posições com folga antes do primeiro bloco, que o formato do Dump não guarda), o dump avisa no stderr e o
  `check` do PacTool acusa divergência (código 3).
- `projeto/PORT_C/Compiler.c` — sincronizado com o Java (build sempre + fallback); `projeto/PORT_C/BinExtractor.c`
  e `.h` com `buildText`/`roundTrips` e escrita direta no arquivo (`BufferedWriter_newFile`; o C não tem
  `OutputStreamWriter`, que antes virava `NULL`). Espelhado em `projeto/Tools/overrides/BinExtractor.c/functions/`
  (`BinExtractor_process`, `BinExtractor_buildText`, `BinExtractor_roundTrips`) para sobreviver ao `j2c.py`.
  No C o `StringWriter` ainda é `J2C_TODO`, então os blocos detalhados caem em `$RAW`; a verificação do arquivo
  inteiro continua valendo.

## JavaME: DAC TFM no `back00.pac`

- `Tools/tcb_char.py` lê campos TIME/SE expandidos (`0xFF` + `u16`) apenas com `allow_expanded=True`.
- `platforms/javame/recursos.py` ativa essa opção em `stage()`, que só precisa das coordenadas dos quadros; o conversor
  Mugen mantém a recusa padrão. `Tools/test_tcb_char.py` percorre `PAC -> stage()` com DAC sintético e o CI JavaME roda o teste.

## iOS 3 (armv7): Undefined symbols `_memset_pattern16`

O clang troca os loops de preenchimento de `GameData.c` (j2c_inflate), `PacExtractor`, `SprExtractor`,
`IndexedImageHelper`, `PacSpriteReader` e `SpriteData` por chamadas a `memset_pattern16`, que o
`libsystem_platform.tbd` do SDK não lista.

- `projeto/platforms/ios3/build.sh` — remendo nº 4: acrescenta `_memset_pattern16` aos símbolos do `.tbd` (idempotente).
- `projeto/platforms/ios3/ios3_main.m` — definição reserva de `memset_pattern16` (link com SDK sem o `.tbd` certo).

## Testes feitos

- `test_pac_tool.py` (novo, roda no CI): gamedata sintético com folga entre HDATs, `check` = 0; char00 (BIN + PNG) com
  `dump` + `build` idênticos; `prepare_assets` com `Dump/` gera `gamedata.pac` e não deixa o `Dump/` vazar para a vista.
- Testes manuais: gamedata com BIN puro (round-trip idêntico), BIN com folga, HDAT de texto truncado (cai em `$RAW`,
  round-trip idêntico); `preparar_dump.py` com mod sintético gerando `gamedata.pac`/`char00.pac`.
- Testes locais: `test_pac_tool.py` (inclui PAC real, byte a byte), `test_tcb_char.py`, `test_convert_assets.py`,
  `test_j2c_regressions.py` (14 testes), compilação JavaME comum/M3G e `javac` do PacTool passaram; `git diff --check`
  limpo.
- A regeneração J2C confirma `Compiler.c`/`.h` idênticos; o port completo ainda tem divergências preexistentes em
  arquivos C/H não cobertos por esta rodada, então
  o passo estrito J2C do CI continua falhando por divergências existentes fora desta alteração.

## Não verificado

- O PAC real anexado validou extração/rebuild isolados, mas não reproduz o conflito descrito no PC: não foi fornecido um
  par identificado como `Mods/<id>/assets/gamedata.pac` e `assets/gamedata.pac`, nem o log/executável que fecha ao extrair.
  Portanto, o round-trip byte a byte não prova o comportamento do executável PC no cenário mod + assets coexistentes.
- A compilação host também não rodou aqui porque o `cc` do sandbox não reconhece `-m32`.
- Não testado num aparelho Android com o modo Dump ligado (é o teste que fecha a correção do gamedata).
- Link do iOS 3 não rodou aqui (sem SDK/Mac); conferir o job `ios3` no CI.
- O job `javame` do CI precisa rodar com o jar novo (o teste cobre o caminho).
- `PORT_C` regenerado pelo `j2c.py` deste repositório continua divergindo do versionado em outros arquivos
  (o `PORT_C` commitado veio de uma versão mais nova do tradutor — 51 funções/23 arquivos antes desta rodada).
  Agora: 46 funções/23 arquivos segundo `port_drift.py`; `Compiler.c`/`.h` são idênticos à regeneração e `BinExtractor.c`
  é ajustado por overrides; as funções do
  `BinExtractor` que o `j2c.py` atual traduz pior (`String.append`/`Arrays.equals` virando `J2C_TODO`, o que
  quebraria o `$RAW`/a verificação) ficaram fixadas em `Tools/overrides/BinExtractor.c/functions/`.
