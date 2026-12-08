# GdtExtractor do port C

O `GdtExtractor_process` gerado dependia de `OutputStreamWriter`, que vira TODO no runtime C e não grava o texto. O override escreve o resultado de `GdtExtractor_extractGdtStream` em UTF-8 com `FileOutputStream`, seguindo o nome `<índice>.gdt.txt` do Java. O parser também tem override: o J2C não traduzia as chamadas `int.append` do `StringBuilder`, deixando TODOs que impediam a geração dos registros. O `PacExtractor` grava também o `.gdt` original, como o Java faz.
