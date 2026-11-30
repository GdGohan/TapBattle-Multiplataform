/* ext_libs.h - constantes das bibliotecas do APK que nao estao em java/ (so em SOURCE/libs_decompiled).
 *
 * Sao `static final` que o javac copia para quem usa; os valores abaixo sao os do bytecode descompilado
 * (SOURCE/libs_decompiled/ext/o.java e com/gdgohan/tapbattle/apk/GlobalH.java).
 * O comentario `j2c: Classe.campo tipo` diz ao j2c.py qual campo Java cada macro representa
 * (necessario quando o nome nao segue Classe_CONSTANTE, como `o.a`).
 *
 * Conferido nos dados reais: as vozes dentro de char*.pac sao WAV PCM 16 bits mono 22050 Hz com
 * cabecalho RIFF (Tools: 39 de 39 cabecalhos lidos), ou seja, o caminho o.a == false (parseWav) e o certo.
 */
#ifndef EXT_LIBS_H
#define EXT_LIBS_H
#include <stdbool.h>
#define ext_o_a           false   /* j2c: o.a boolean */
#define GlobalH_isPriv    false   /* j2c: GlobalH.isPriv boolean */
#endif
