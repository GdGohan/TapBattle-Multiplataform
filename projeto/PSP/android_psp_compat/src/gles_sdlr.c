/* gles_sdlr.c - backend de GPU do jogo traduzido: desenha a geometria texturizada com SDL_Renderer (SDL_RenderGeometry).
 * Para PCs (Windows/Linux/macOS): o rasterizador por software (gles_soft.c) custa ~18 ms/quadro a 960x544; aqui a GPU faz o trabalho
 * e a resolucao passa a ser a da JANELA (o jogo desenha em 480x272 logicos; a geometria e rasterizada em pixels reais).
 * Texturas ficam em RGBA 8888 sem perda (compact = false). O alfa das texturas ja vem pre-multiplicado do gles_core: os fatores de
 * mistura GL sao repassados tal e qual (SDL_ComposeCustomBlendMode). Limitacao: GL_REPEAT so e tratado dentro de uma repeticao por triangulo. */
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "gles_backend.h"
#if defined(AP_SDL) && !defined(TCB_SDL12)
#include <SDL.h>
#if SDL_VERSION_ATLEAST(2, 0, 18)
#define TCB_SDLR 1
#endif
#endif
#include "gles_soft.h"

#ifdef TCB_SDLR
typedef struct { SDL_Texture *t; int w, h; SDL_BlendMode mode; int lin; } RTex;
static SDL_Renderer *g_r;
static RTex *g_cur;
static bool g_lin, g_rep, g_blOn;
static GLenum g_bs = GL_ONE, g_bd = GL_ZERO;
static SDL_BlendMode g_mode = SDL_BLENDMODE_NONE;
static SDL_Texture *g_video;

void gles_sdlr_set_renderer(void *r) { g_r = (SDL_Renderer *)r; }

static SDL_BlendFactor bf(GLenum f) {
  switch (f) {
    case GL_ZERO: return SDL_BLENDFACTOR_ZERO; case GL_ONE: return SDL_BLENDFACTOR_ONE;
    case GL_SRC_ALPHA: return SDL_BLENDFACTOR_SRC_ALPHA; case GL_ONE_MINUS_SRC_ALPHA: return SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA;
    case GL_DST_ALPHA: return SDL_BLENDFACTOR_DST_ALPHA; case GL_SRC_COLOR: return SDL_BLENDFACTOR_SRC_COLOR;
    case GL_ONE_MINUS_SRC_COLOR: return SDL_BLENDFACTOR_ONE_MINUS_SRC_COLOR; case GL_DST_COLOR: return SDL_BLENDFACTOR_DST_COLOR;
    default: return SDL_BLENDFACTOR_ONE;
  }
}
static void mode_update(void) {
  g_mode = !g_blOn ? SDL_BLENDMODE_NONE
         : SDL_ComposeCustomBlendMode(bf(g_bs), bf(g_bd), SDL_BLENDOPERATION_ADD, SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA, SDL_BLENDOPERATION_ADD);
}

static bool s_init(int w, int h) { (void)w; (void)h; return g_r != NULL; }
static void s_nop(void) {}
static void s_clear(uint32_t abgr, bool color, bool depth) {
  (void)depth; if (!color || !g_r) return;
  SDL_SetRenderDrawColor(g_r, abgr & 0xFF, (abgr >> 8) & 0xFF, (abgr >> 16) & 0xFF, 255); SDL_RenderClear(g_r);
}
static void s_sc(bool en, int x, int y, int w, int h) {
  if (!g_r) return; SDL_Rect r = { x, y, w, h }; SDL_RenderSetClipRect(g_r, en ? &r : NULL);
}
static void s_bl(bool en, GLenum s, GLenum d) { g_blOn = en; g_bs = s; g_bd = d; mode_update(); }
static void *s_tc(const GLTexImage *i) {
  size_t n = (size_t)i->pw * i->ph; uint32_t *px = (uint32_t *)i->data; uint32_t *tmp = NULL;
  if (i->idx) { tmp = (uint32_t *)malloc(n * 4); if (!tmp) return NULL; for (size_t k = 0; k < n; k++) tmp[k] = i->clut[i->idx[k]]; px = tmp; }
  RTex *t = (RTex *)calloc(1, sizeof *t);
  if (t) {
    t->t = SDL_CreateTexture(g_r, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STATIC, i->pw, i->ph);
    if (!t->t) { free(t); t = NULL; } else { t->w = i->pw; t->h = i->ph; t->lin = -1; t->mode = SDL_BLENDMODE_INVALID; SDL_UpdateTexture(t->t, NULL, px, i->pw * 4); }
  }
  free(tmp); return t;
}
static void s_td(void *h) { RTex *t = (RTex *)h; if (!t) return; if (g_cur == t) g_cur = NULL; SDL_DestroyTexture(t->t); free(t); }
static void s_tb(void *h, bool lin, bool rep) { g_cur = (RTex *)h; g_lin = lin; g_rep = rep; }

static inline SDL_Color col(uint32_t c) { SDL_Color o = { (Uint8)(c & 0xFF), (Uint8)((c >> 8) & 0xFF), (Uint8)((c >> 16) & 0xFF), (Uint8)(c >> 24) }; return o; }
static inline SDL_Vertex mk(const GLVertex *v) { SDL_Vertex o; o.position.x = v->x; o.position.y = v->y; o.color = col(v->color); o.tex_coord.x = v->u; o.tex_coord.y = v->v; return o; }

static void s_dr(GLenum m, const GLVertex *v, int n, bool textured) {
  if (!g_r || n < 3) return;
  int cnt = (m == GL_TRIANGLES) ? (n / 3) * 3 : (m == GL_TRIANGLE_STRIP || m == GL_TRIANGLE_FAN) ? (n - 2) * 3 : 0;
  if (cnt <= 0) return;
  static SDL_Vertex *buf; static int cap;
  if (cnt > cap) { SDL_Vertex *nb = (SDL_Vertex *)realloc(buf, (size_t)cnt * sizeof *buf); if (!nb) return; buf = nb; cap = cnt; }
  int o = 0;
  if (m == GL_TRIANGLES) for (int i = 0; i < cnt; i++) buf[o++] = mk(&v[i]);
  else if (m == GL_TRIANGLE_STRIP) for (int i = 0; i + 2 < n; i++) { buf[o++] = mk(&v[i]); buf[o++] = mk(&v[i + 1]); buf[o++] = mk(&v[i + 2]); }
  else for (int i = 1; i + 1 < n; i++) { buf[o++] = mk(&v[0]); buf[o++] = mk(&v[i]); buf[o++] = mk(&v[i + 1]); }
  SDL_Texture *tx = NULL;
  if (textured && g_cur) {
    tx = g_cur->t;
    if (g_rep) {                                     /* GL_REPEAT: leva cada triangulo para a repeticao [0,1) dele */
      for (int i = 0; i + 2 < cnt; i += 3) {
        float u0 = fminf(buf[i].tex_coord.x, fminf(buf[i + 1].tex_coord.x, buf[i + 2].tex_coord.x)), v0 = fminf(buf[i].tex_coord.y, fminf(buf[i + 1].tex_coord.y, buf[i + 2].tex_coord.y));
        float fu = floorf(u0), fv = floorf(v0);
        if (fu != 0 || fv != 0) for (int k = 0; k < 3; k++) { buf[i + k].tex_coord.x -= fu; buf[i + k].tex_coord.y -= fv; }
      }
    }
    if (g_cur->mode != g_mode) { SDL_SetTextureBlendMode(tx, g_mode); g_cur->mode = g_mode; }
    if (g_cur->lin != (int)g_lin) { SDL_SetTextureScaleMode(tx, g_lin ? SDL_ScaleModeLinear : SDL_ScaleModeNearest); g_cur->lin = (int)g_lin; }
  } else {
    SDL_SetRenderDrawBlendMode(g_r, g_mode);
  }
  SDL_RenderGeometry(g_r, tx, buf, cnt, NULL, 0);
}
/* quadro de video (FFmpeg) 480x272 ABGR: tela cheia por cima do jogo */
static void s_blit(const uint32_t *px, int w, int h) {
  if (!g_r || !px) return;
  if (!g_video) g_video = SDL_CreateTexture(g_r, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STREAMING, w, h);
  if (!g_video) return;
  SDL_UpdateTexture(g_video, NULL, px, w * 4); SDL_SetTextureBlendMode(g_video, SDL_BLENDMODE_NONE);
  SDL_RenderSetClipRect(g_r, NULL); SDL_RenderCopy(g_r, g_video, NULL, NULL);
}

static GLBackend B = { s_init, s_nop, s_nop, s_nop, s_clear, s_sc, s_bl, s_tc, s_td, s_tb, s_dr, false, s_blit };
const GLBackend *gles_backend_sdlr(void) { return &B; }
/* captura da janela (para TCB_SHOT_DIR): pixels reais em ABGR; devolve true se leu */
bool gles_sdlr_read_pixels(uint32_t *out, int w, int h) { return g_r && SDL_RenderReadPixels(g_r, NULL, SDL_PIXELFORMAT_ABGR8888, out, w * 4) == 0; }
#else
const GLBackend *gles_backend_sdlr(void) { return NULL; }     /* fora do SDL2 ou SDL < 2.0.18 (sem SDL_RenderGeometry) */
void gles_sdlr_set_renderer(void *r) { (void)r; }
bool gles_sdlr_read_pixels(uint32_t *out, int w, int h) { (void)out; (void)w; (void)h; return false; }
#endif
