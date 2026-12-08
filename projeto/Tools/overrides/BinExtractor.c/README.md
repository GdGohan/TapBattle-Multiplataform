BinExtractor.c: o dump do BIN confere o ARQUIVO INTEIRO (BinBuilder_build do texto == bytes originais) e, se o
formato detalhado nao reproduzir, refaz tudo em $RAW (avisando no stderr quando nem o $RAW volta). Como o j2c ainda nao
gera StringWriter, o texto e montado num arquivo temporario (tmpfile). O override de writeVerifiedBlock agora tambem
usa esse buffer para produzir e validar os HDATs detalhados, em vez de cair sempre no TODO e perder a representacao.

As funcoes writeVerifiedBlock/quoteText/escapeText/decodeExact tambem estao aqui porque o j2c.py deste repositorio
traduz pior do que o PORT_C commitado (String.append/Arrays.equals virando J2C_TODO, que quebraria o $RAW e a
verificacao). As strings $TXT sao gravadas em escapes de bytes \xHH, uma forma textual valida e independente de charset
que preserva exatamente o conteudo do PAC; a regeneracao continua idempotente. Ver CHANGES_rodada13.md.
