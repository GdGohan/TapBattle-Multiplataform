# PacExtractor do port C

`PacExtractor_processEntryWithIndex` preserva `.gdt` como bytes originais, em vez de chamar o `GdtExtractor` gerado, cujo caminho de escrita textual não é suportado corretamente pelo runtime C (`OutputStreamWriter` vira TODO/nulo). Para `gamedata.pac`, também grava o segmento chamado `.dac` sem decodificar: nesse PAC ele é o BIN global que `GameData.binCnv` consome. Isso evita perda de dados e mantém identidade binária no Dump.

O override é intencionalmente apenas para o port C. O `java/extractor/PacExtractor.java` mantém os extratores Java normais; o PacTool e os demais consumidores Java continuam usando seus caminhos de extração/build com round-trip verificado.
