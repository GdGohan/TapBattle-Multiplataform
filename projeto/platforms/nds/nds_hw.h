#ifndef NDS_HW_H
#define NDS_HW_H
/* nds_hw.h - o motor 3D do Nintendo DS, exposto por inteiros.
 *
 * Os tipos do android_psp_compat (GL_TRIANGLES, GLenum, Thread...) batem de frente com os do
 * videoGL.h do libnds. Por isso so nds_hw.c inclui <nds.h>: o resto do jogo conversa com ele
 * por esta API, igual ao ctr_hw.c do port 3DS.
 *
 * Coordenadas: do jogo (480x272, origem no canto superior esquerdo), como o gles_core entrega.
 * A tela do DS mostra o quadro inteiro reduzido e centralizado (256x145 com 23 px de barra). */

void nds_hw_video_init(void);          /* videoSetMode(MODE_0_3D) + VRAM de textura + glInit */
void nds_hw_begin(void);               /* comeca o quadro: limpa o motor (a limpeza em si vem do clear) */
void nds_hw_clear(int rgb15, int alpha); /* pinta o quadro inteiro (alpha 0..31) */
void nds_hw_blend(int on);             /* liga/desliga a mistura alfa (GL_BLEND) */
void nds_hw_view(int x, int y, int w, int h);   /* recorte (scissor) em coords do jogo; w/h <= 0 = tela toda */
void nds_hw_end(void);                 /* manda a lista para o motor (glFlush) */

/* Texturas. pal = 1: idx/clut (8 bpp, paleta 15 bits); pal = 0: px15 (RGB15 + bit de alfa). */
int  nds_hw_tex_new(int w, int h, int pal, const void *idx, const unsigned short *clut, const unsigned short *px15);
void nds_hw_tex_free(int id);
void nds_hw_tex_bind(int id, int linear, int repeat);
int  nds_hw_tex_vram_bytes(void);      /* diagnostico: VRAM ocupada pelas texturas */

void nds_hw_flush(void);               /* manda o lote de triangulos pendente ao motor */

/* Triangulos. v: 7 inteiros por vertice (x, y, u, v em texels, r, g, b 0..255), nv = multiplo de 3.
 * alpha: 0..31 (POLY_ALPHA do DS, que e por poligono: o motor nao tem alfa por vertice). */
void nds_hw_tri(const int *v, int nv, int alpha, int textured);

#endif
