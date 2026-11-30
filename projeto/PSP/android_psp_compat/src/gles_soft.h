#ifndef GLES_SOFT_H
#define GLES_SOFT_H
/* Backend GL por software (src/gles_soft.c). */
#include <stdint.h>
#include <stddef.h>
#include "gles_backend.h"
#define GS_W 480
#define GS_H 272
const GLBackend *gles_backend_soft(void);
const uint32_t *gles_soft_framebuffer(void);      /* GS_W x GS_H, ABGR (R no byte baixo) */
/* diagnostico (harness) */
extern uint32_t gs_fb[GS_W * GS_H];
extern long g_draws, g_tris, g_texn; extern int g_traceThisFrame;
extern size_t g_pspTexBytes, g_hostTexBytes, g_t8, g_blank;
#endif
