#ifndef GLES_ES1_H
#define GLES_ES1_H
/* Backend de OpenGL ES 1.1 (gles_es1.c). Usavel tambem por codigo que nao inclui os cabecalhos do jogo. */
#include <stdbool.h>
void gles_es1_screen(int pw, int ph, bool rotated);                        /* tamanho real do framebuffer; rotated = tela em pe com o jogo deitado */
void gles_es1_unproject(float px, float py, float *x, float *y);           /* toque em pixels reais -> tela logica */
#endif
