/* nds_soft_stub.c - o Nintendo DS desenha no motor 3D (gles_nds.c); o rasterizador por software (gles_soft.c)
 * sai do build do DS porque so ocupava RAM (quadro de 480x272 + buffers de triangulo = ~700 KB de .bss).
 * O boot ainda pede a escala ao rasterizador: aqui ela e fixa em 480x272 e nao ha quadro por software. */
#include "gles_soft.h"

int gs_w = GS_BASE_W, gs_h = GS_BASE_H;          /* GS_W / GS_H de todo o jogo */
uint32_t *gs_fb;                                  /* sem quadro em RAM */
long g_draws, g_tris; int g_traceThisFrame;
size_t g_pspTexBytes, g_hostTexBytes, g_t8, g_blank;
long g_texn;

void gles_soft_request_scale(int scale) { (void)scale; }
int  gles_soft_scale_default(void) { return 1; }
void gles_soft_set_scale(int scale) { (void)scale; }
void gles_soft_set_size(int w, int h) { (void)w; (void)h; }
const uint32_t *gles_soft_framebuffer(void) { return NULL; }
const GLBackend *gles_backend_soft(void) { return NULL; }   /* quem pedir cai no backend do motor 3D */
