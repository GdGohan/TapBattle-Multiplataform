# DacExtractor C: preservar o Dump textual

O override `DacExtractor_fixedToPixels` substitui operações `BigDecimal` externas que o port C ainda não implementa. Ele converte os valores 16.16 em decimal exato (até 16 casas), mantendo round-trip ao recompilar. O `Printer` correspondente grava os campos textuais e `$ANO_` diretamente no arquivo `.dac.txt`.
