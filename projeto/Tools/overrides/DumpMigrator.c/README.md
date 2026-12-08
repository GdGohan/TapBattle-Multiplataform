# DumpMigrator C: reconhecer os cabeçalhos `$ANO_` sem regex

O migrador gerado tentava contar os índices `$ANO_` usando `Pattern`/`Matcher`. Esse caminho no port C não é confiável: um `.dac.txt` com cabeçalhos válidos podia resultar em `DAC sem $ANO_` e impedir o carregamento PC. O override faz a varredura literal do texto, aceita espaços ASCII entre o marcador e o índice e limita o índice ao intervalo representável pelo formato.

A mudança é apenas no port C. O código Java continua usando a regex Java funcional.
