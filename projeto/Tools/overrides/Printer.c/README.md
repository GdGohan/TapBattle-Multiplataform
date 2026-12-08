# Printer C: saída textual do DacExtractor

`DacExtractor_process` precisa produzir `NNN.dac.txt`, mas o `Printer` traduzido ainda dependia de `PrintStream`/`String.format` não implementados no runtime C, e o construtor usava `Vars_new__1`, cujo `this(...)` também era TODO. O override inicializa `Vars` corretamente, formata os únicos especificadores usados pelo extrator (`%d` e `%s`) e grava cada linha no `OutputStream` com indentação. Assim, PACs com DAC de animação voltam a gerar Dumps textuais no PC.

O segmento `gamedata.pac` chamado `.dac` permanece intencionalmente cru no Dump: nesse PAC ele contém a tabela BIN global lida por `GameData.binCnv`, não uma animação DAC. DACs normais continuam sendo exportados como `.dac.txt`.
