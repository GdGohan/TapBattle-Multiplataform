#ifndef GLES_BACKEND_H
#define GLES_BACKEND_H
/* Interface privada entre gles_core.c (portavel) e o backend (GU no PSP / gravador nos testes). */
#include "android_psp.h"
typedef struct {
  bool (*init)(int fbW, int fbH);
  void (*shutdown)(void);
  void (*begin)(void);
  void (*end)(void);
  void (*clear)(uint32_t abgr, bool color, bool depth);
  void (*scissor)(bool enable, int x, int y, int w, int h);          /* topo-esquerdo */
  void (*blend)(bool enable, GLenum src, GLenum dst);
  void *(*tex_create)(const GLTexImage *img);                        /* devolve handle */
  void (*tex_destroy)(void *h);
  void (*tex_bind)(void *h, bool linear, bool repeat);               /* NULL = sem textura */
  void (*draw)(GLenum mode, const GLVertex *v, int n, bool textured);
  bool compact;                                                      /* aceita texturas recortadas e com paleta (idx/clut) */
  void (*blit)(const uint32_t *abgr, int w, int h);                  /* quadro de video w x h (480x272) em tela cheia; NULL = nao suporta */
} GLBackend;
extern const GLBackend *g_gl_backend;
const GLBackend *gles_stereo_real(void);     /* gles_stereo.c: o backend por baixo do embrulho de VR */
const GLBackend *gles_backend_gu(void);       /* gles_psp.c (so no PSP) */
const GLBackend *gles_backend_record(void);   /* test/ (host) */
const GLBackend *gles_backend_c3d(void);      /* gles_c3d.c: GPU do 3DS (citro3d); NULL fora do build 3ds-gpu */
void gles_c3d_set_bottom(bool on);
const GLBackend *gles_backend_nds(void);     /* platforms/nds/gles_nds.c: motor 3D do Nintendo DS */
const GLBackend *gles_backend_sdlr(void);     /* gles_sdlr.c: GPU via SDL_Renderer (PCs); NULL se indisponivel */
void gles_sdlr_set_renderer(void *sdlRenderer);
bool gles_sdlr_read_pixels(uint32_t *abgr, int w, int h);
#ifdef __PSP__
void gles_psp_frame_with_overlay(void (*fn)(void));   /* gles_psp.c */
void gles_psp_set_overlay(void (*fn)(void));          /* desenha fn por cima do jogo no fim de cada quadro */
#endif
#endif
