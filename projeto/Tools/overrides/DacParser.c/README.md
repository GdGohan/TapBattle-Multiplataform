# DacParser C: índices DAC sem regex

Os handlers de `$ANO_` e `$MPT_` leem o índice decimal diretamente do texto em vez de depender de `Pattern`/`Matcher`, reduzindo a dependência de compatibilidade de regex no runtime C. O leitor de linhas remove um BOM UTF-8 inicial, que pode preceder o primeiro cabeçalho de Dumps exportados por editores Windows. Os limites protegem contra índices fora da faixa do formato.
