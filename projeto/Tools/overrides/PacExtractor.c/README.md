# PacExtractor do port C

`PacExtractor_processEntryWithIndex` espelha o Java: para GDT chama `GdtExtractor_process`, que grava `.gdt.txt`, e também preserva `.gdt` bruto. O override de `GdtExtractor_process` usa `FileOutputStream`, pois `OutputStreamWriter` vira TODO/nulo no runtime C. Para `gamedata.pac`, o segmento rotulado `dac` é a tabela BIN global que `GameData.binCnv` consome; o Java o envia ao `BinExtractor`, que grava `.dac.txt` com fallback `$RAW` lossless quando não consegue a representação detalhada. O C agora segue o mesmo caminho.

Os overrides são intencionalmente apenas para o port C. PNG/WAV/MP4/WebP continuam como mídia binária, e os tipos sem extrator textual Java continuam preservados como arquivos brutos. O PacTool e os demais consumidores Java mantêm os caminhos Java com round-trip verificado.
