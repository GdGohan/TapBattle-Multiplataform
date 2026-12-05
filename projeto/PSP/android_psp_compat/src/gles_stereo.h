#ifndef GLES_STEREO_H
#define GLES_STEREO_H
/* Profundidade por camada (estereo) sobre o backend GL: ver gles_stereo.c. */
#include <stdbool.h>
#include "gles_backend.h"
enum {
  GLES_STEREO_OFF = 0,
  GLES_STEREO_VR  = 1,      /* celular em oculos (Cardboard): um olho por metade da tela, proporcao do jogo mantida */
  GLES_STEREO_SBS = 2,      /* lado a lado comprimido (TV/projetor 3D, OpenXR): cada olho ocupa a metade inteira */
  GLES_STEREO_NATIVE = 3    /* o backend le gles_stereo_depth() e desenha os olhos sozinho (3DS) */
};
void  gles_stereo_set_mode(int mode);               /* vale a partir do proximo quadro */
int   gles_stereo_mode(void);
void  gles_stereo_sync(int fbW, int fbH);           /* gles_core.c, antes de cada begin(): troca o g_gl_backend se o modo mudou */
void  gles_stereo_set_strength(float px);           /* deslocamento maximo entre olhos (tela de 480 de largura); 0 = sem profundidade */
float gles_stereo_strength(void);
void  gles_stereo_set_depth(float d);               /* profundidade dos proximos desenhos (+ = atras da tela) */
float gles_stereo_depth(void);
float gles_stereo_depth_for_prio(int prio);         /* camada do objeto do jogo -> profundidade */
bool  gles_stereo_active(void);
/* "Arena no mundo": os desenhos marcados como mundo sao ampliados (zoom) e deslocados; o resto (HUD, menus) fica preso na tela.
 * ox/oy = deslocamento em fracao da largura/altura. zoom <= 1 desliga. */
void  gles_stereo_set_view(float zoom, float ox, float oy);
void  gles_stereo_set_world(bool on);               /* proximos desenhos fazem parte da arena */
bool  gles_stereo_world(void);
void  gles_stereo_fill(bool on);                    /* VR: proximos desenhos enchem a vista do olho (camera), sem as barras do jogo */
float gles_stereo_fill_aspect(float normal);        /* proporcao largura/altura que um desenho "fill" ocupa na tela */
void  gles_stereo_unmap(float *x, float *y, float w, float h);   /* toque na tela dividida -> coordenada do jogo */
void *gles_tex_from_abgr(const uint32_t *px, int w, int h, float *su, float *sv);   /* textura direto no backend atual (libere com tex_destroy) */
#endif
