# PacTool: o PacBuilder do jogo como ferramenta

O jogo guarda tudo em arquivos `.pac` (tabela de segmentos `png`, `bin`, `cnv`, `dac`, `spr`, `wav`, `vid`, `web`). O **modo Dump** do jogo (e do app Android) extrai um `.pac` para uma pasta de texto-fonte:

```
Dump/gamedata/000.cnv.txt
Dump/gamedata/000.dac.txt     ← na verdade um BIN: $COUNT + $HDAT_i { $COL, $ROW, $SZ, $RAW/conteúdo }
Dump/char00/000.bin.txt
Dump/char00/000.png
Dump/char00/.dumpfmt          ← versão do formato (DumpMigrator)
```

Quem transforma isso de volta em binário é o `PacBuilder` (`java/builder`) + o `RealPacBuilder` (`java/util`), e quem lê é o `PacExtractor` (`java/extractor`). Eles moram dentro do jogo, então até agora os montadores JavaME (e qualquer script) só sabiam usar `.pac` **já pronto**: um mod distribuído com a pasta `Dump/` não compilava.

O **PacTool** é esse mesmo código numa linha de comando, sem Android:

- `src/PacTool.java`: a ferramenta (comandos abaixo);
- `build.py`: compila o `PacTool.jar` a partir de `java/builder`, `java/builder/bin`, `java/builder/dac`, `java/util`, `java/ExtractBinChar`, `java/Extras`, `java/extractor`, `java/legacy` e `java/DumpMigrator.java`, com stubs mínimos para o que é do app (`GameData.isZip`, `LogUtil`, `Utility`, `DbExtractor` sem Apache POI e `BitmapFactory` só com as dimensões de webp/png). Não há cópia da lógica: o que o jogo gera, o jar gera igual.

## Compilar

Precisa de um JDK (8 a 25). O jar fica em `build/PacTool.jar` (fora do Git):

    python projeto/Tools/pac_tool/build.py                 # javac do PATH/JAVA_HOME
    python projeto/Tools/pac_tool/build.py --jdk "D:/jdk-17"   # ou uma pasta de JDK

No CI, o job `javame` compila o jar antes de montar os JARs e roda `python projeto/Tools/test_pac_tool.py`.

## Comandos

    java -jar PacTool.jar <comando> ...

| Comando | Faz |
|---|---|
| `build <pasta-do-pack> <saida.pac>` | compila os textos (`.bin.txt`/`.cnv.txt`/`.dac.txt`) numa cópia temporária e empacota; a pasta original não é tocada |
| `pack <pasta-do-pack> <saida.pac>` | só empacota (a pasta já está binária) |
| `dump <arquivo.pac> <pasta-saida>` | extrai para `<pasta-saida>/<nome>/` no formato do modo Dump |
| `dumpall <pasta-de-pacs> <pasta-saida>` | `dump` de todos os `.pac` da pasta |
| `buildall <pasta-do-dump> <pasta-saida>` | `build` de cada subpasta (`Dump/gamedata` → `gamedata.pac`) |
| `check <arquivo.pac>` | `dump` + `build` e confere o round-trip byte a byte |
| `list <arquivo.pac>` | lista os segmentos (tipo e tamanho) |
| `info <pasta-do-pack>` | mostra o que o `build` faria na pasta |

Códigos de saída: `0` ok, `1` erro, `2` uso errado, `3` (só no `check`) round-trip divergente.

Exemplos:

    # o gamedata.pac do jogo volta byte a byte?
    java -jar PacTool.jar check assets/gamedata.pac

    # mod com a pasta Dump do jogo -> .pac
    java -jar PacTool.jar buildall Mods/meu-mod/assets/Dump /tmp/pacs

    # .pac -> Dump (para editar) -> .pac
    java -jar PacTool.jar dump assets/char00.pac /tmp/dump
    java -jar PacTool.jar build /tmp/dump/char00 /tmp/char00.pac

## Nos montadores

`projeto/Tools/pac_tool.py` é o invólucro Python usado pelos montadores:

- `find_jar('')`: `--pac-tool`, depois `$PAC_TOOL`, depois o jar do repositório;
- `prepare_assets(assets)`: se `assets/` (ou `assets/Dump`) tem Dump, compila cada pack em `.pac` e devolve uma **vista temporária** de `assets/` com esses `.pac` no lugar da pasta `Dump/` (hardlink para os outros arquivos, porque `.ogg`/`.pac` somam centenas de MB). Sem Dump, devolve a própria pasta. O `cleanup()` devolve o espaço;
- `pack_dump_fallback`: só para Dump **já binário** (sem `.bin.txt`/`.cnv.txt`/`.dac.txt`), quando o jar não existe. Com texto e sem jar, os scripts param com uma mensagem dizendo como compilar.

`projeto/platforms/javame/preparar_dump.py` usa o mesmo módulo para transformar `Mods/<id>/assets/Dump/...` em `build-mods/<id>/*.pac` (para passar ao montador com `--mod-assets`), e os dois `montar.py` (`javame` e `javame-m3g`) chamam `prepare_assets` antes de gerar os recursos — assim um mod que só traz o Dump entra no JAR.

Para os demais perfis de assets, `projeto/Tools/prepare_dump_tree.py ASSETS_IN ASSETS_OUT` compila os Dumps da base e de cada mod antes da conversão de texturas. Reconhece `assets/Dump/<pack>/`, `assets/Mods/<id>/assets/Dump/<pack>/` e também `Mods/<id>/Dump/<pack>/` (nesta última forma os PACs são postos em `Mods/<id>/assets/`). O `.pac` compilado pelo Dump substitui o de mesmo nome; as fontes Dump são removidas somente da vista preparada. O workflow chama esse passo antes de `tcb_convert_assets.py` nos perfis PSP, lowmem e web, então os artefatos `TCB-assets-*` e `TCB-mods-*` já levam os PACs compilados e otimizados. O artefato PC preserva o Dump original para o carregador do jogo.

## Mod só com `.pac` (sem Dump)

É o caminho de sempre e continua igual: se `assets/` não tem `Dump/`, `prepare_assets` devolve a própria pasta, os
`.pac` do mod são lidos como qualquer outro arquivo e **o jar não é necessário**. O Dump é opcional pack a pack: um
mod pode trazer `gamedata.pac` pronto e só `Dump/char00/` para editar um personagem — o `preparar_dump.py` copia o
`.pac` e compila o `Dump/` na mesma saída, e o montador vê os dois.

Se `assets/` tiver um `.pac` e o `Dump/` tiver um pack **com o mesmo nome**, vale o Dump (é o que o jogo faz: com a
pasta `Dump/` ele compila e carrega ela, ignorando o `.pac`), com um aviso no console em vez de erro.

## Limites

- O Dump segue os extratores Java: BIN/CNV/DAC/GDT compatíveis têm `.txt`; GDT também mantém `NN.gdt`. PNG/WAV/MP4/WebP permanecem como mídia, e `.db`/`.dat` saem brutos. O DAC global de `gamedata.pac` sai como `.dac.txt` via `BinExtractor`, com `$RAW` quando a forma detalhada não recompila byte a byte.
- `check`/`dump` só reproduzem pacotes que o jogo conhece: `gamedata`, `text00`, `charNN`, `cardNNN`, `backNN` e `NNN.spr`. Um `.pac` genérico (sem esses nomes) não tem Dump reversível — o `check` acusa divergência em vez de gerar lixo.
- O `BinExtractor` grava detalhado só quando o formato **do arquivo inteiro** volta byte a byte; senão cai em `$RAW` (identidade). É o que garante que o `gamedata.pac`/`text00.pac` do Dump compile e o jogo leia exatamente o mesmo BIN.
