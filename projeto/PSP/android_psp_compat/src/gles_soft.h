#ifndef GLES_SOFT_H
#define GLES_SOFT_H
/* Backend GL por software (src/gles_soft.c). */
#include <stdint.h>
#include <stddef.h>
#include "gles_backend.h"
/* Resolucao de render do rasterizador. Base = a tela do PSP (480x272). Nos PCs o render sobe para 2x (960x544) por padrao:
 * a otimizacao de baixa resolucao so vale onde falta CPU/RAM (consoles, celular). TCB_SCALE=1..4 forca; -DTCB_RENDER_SCALE=n fixa. */
#define GS_BASE_W 480
#define GS_BASE_H 272
extern int gs_w, gs_h;
#define GS_W gs_w
#define GS_H gs_h
void gles_soft_request_scale(int scale);       /* pedido explicito (ex.: --scale=3): vence o padrao da plataforma */
int  gles_soft_scale_default(void);          /* escala padrao desta plataforma (1..4) */
void gles_soft_set_scale(int scale);         /* aloca o framebuffer; chamar ANTES de GLES_init */
void gles_soft_set_size(int w, int h);       /* tamanho logico livre (GPU com tela larga: largura = 272 x proporcao da tela) */
const GLBackend *gles_backend_soft(void);
const uint32_t *gles_soft_framebuffer(void);      /* gs_w x gs_h, ABGR (R no byte baixo) */
/* diagnostico (harness) */
extern uint32_t *gs_fb;                      /* gs_w x gs_h */
extern long g_draws, g_tris, g_texn; extern int g_traceThisFrame;
extern size_t g_pspTexBytes, g_hostTexBytes, g_t8, g_blank;
#endif
