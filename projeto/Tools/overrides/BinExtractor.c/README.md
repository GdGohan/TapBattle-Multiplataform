BinExtractor.c: o dump do BIN confere o ARQUIVO INTEIRO (BinBuilder_build do texto == bytes originais) e, se o
formato detalhado nao reproduzir, refaz tudo em $RAW (avisando no stderr quando nem o $RAW volta). O j2c ainda nao
gera StringWriter/OutputStreamWriter, entao o texto e montado num arquivo temporario (tmpfile) e o resultado e escrito
direto no arquivo com BufferedWriter_newFile (antes BufferedWriter_new(J2C_TODO(...)) virava NULL e o dump nao gravava
nada).

As funcoes writeVerifiedBlock/quoteText/escapeText/decodeExact tambem estao aqui porque o j2c.py deste repositorio
traduz pior do que o PORT_C commitado (String.append/Arrays.equals virando J2C_TODO, que quebraria o $RAW e a
verificacao); com elas, a regeneracao fica identica ao PORT_C. Ver CHANGES_rodada13.md.
