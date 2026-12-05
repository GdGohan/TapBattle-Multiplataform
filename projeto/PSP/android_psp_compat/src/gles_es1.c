/* gles_es1.c - backend de GPU em OpenGL ES 1.1 (pipeline fixo), para iOS 3. O mesmo codigo roda no OpenGL 1.1 do PC (test/es1_win.c).
 * Os vertices ja chegam projetados em coordenadas da tela logica; aqui so falta leva-los para a tela real. */
#ifdef TCB_ES1
#include <stdlib.h>
#include <string.h>
#include "gles_backend.h"
#include "gles_soft.h"
#include "gles_es1.h"
#undef glViewport
#undef glScissor
#undef glClearColor
#undef glClear
#undef glEnable
#undef glDisable
#undef glBlendFunc
#undef glGenTextures
#undef glDeleteTextures
#undef glBindTexture
#undef glTexParameteri
#undef glTexImage2D
#undef glDrawArrays
#undef glPixelStorei
#ifdef _WIN32
#define GLAPI extern __attribute__((stdcall))
#else
#define GLAPI extern
#endif
GLAPI void glViewport(GLint, GLint, GLsizei, GLsizei);
GLAPI void glScissor(GLint, GLint, GLsizei, GLsizei);
GLAPI void glClearColor(GLfloat, GLfloat, GLfloat, GLfloat);
GLAPI void glClear(uint32_t);
GLAPI void glEnable(GLenum);
GLAPI void glDisable(GLenum);
GLAPI void glBlendFunc(GLenum, GLenum);
GLAPI void glGenTextures(GLsizei, GLuint *);
GLAPI void glDeleteTextures(GLsizei, const GLuint *);
GLAPI void glBindTexture(GLenum, GLuint);
GLAPI void glTexParameteri(GLenum, GLenum, GLint);
GLAPI void glTexImage2D(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void *);
GLAPI void glDrawArrays(GLenum, GLint, GLsizei);
GLAPI void glPixelStorei(GLenum, GLint);
GLAPI void glMatrixMode(GLenum);
GLAPI void glLoadMatrixf(const GLfloat *);
GLAPI void glLoadIdentity(void);
GLAPI void glEnableClientState(GLenum);
GLAPI void glVertexPointer(GLint, GLenum, GLsizei, const void *);
GLAPI void glTexCoordPointer(GLint, GLenum, GLsizei, const void *);
GLAPI void glColorPointer(GLint, GLenum, GLsizei, const void *);

typedef struct { GLuint id; int lin, rep; bool blank; } ETex;
static int g_pw = 480, g_ph = 320, g_rot;            /* framebuffer real; g_rot: aparelho deitado desenhando numa tela em pe */
static float g_sc = 1, g_ox, g_oy;                   /* tela logica -> tela deitada, com a proporcao mantida */
static ETex *g_cur; static bool g_tx, g_sci; static GLuint g_bound; static GLuint g_video;

static void fit(void) {
  float lw = (float)(g_rot ? g_ph : g_pw), lh = (float)(g_rot ? g_pw : g_ph);
  g_sc = lw / GS_W < lh / GS_H ? lw / GS_W : lh / GS_H;
  g_ox = (lw - GS_W * g_sc) / 2; g_oy = (lh - GS_H * g_sc) / 2;
}
void gles_es1_screen(int pw, int ph, bool rotated) { g_pw = pw; g_ph = ph; g_rot = rotated; fit(); }
/* ponto do framebuffer real (origem no alto, a esquerda) -> tela logica do jogo */
void gles_es1_unproject(float px, float py, float *x, float *y) {
  float lx = g_rot ? py : px, ly = g_rot ? (float)g_pw - px : py;
  *x = (lx - g_ox) / g_sc; *y = (ly - g_oy) / g_sc;
}
static bool e_init(int w, int h) { (void)w; (void)h; fit(); return true; }
static void e_nop(void) {}
static void full_scissor(void) {                     /* so a area do jogo: fora dela ficam as barras pretas */
  int x = (int)g_ox, y = (int)g_oy, w = (int)(GS_W * g_sc + .5f), h = (int)(GS_H * g_sc + .5f);
  if (g_rot) glScissor(g_pw - y - h, g_ph - x - w, h, w); else glScissor(x, g_ph - y - h, w, h);
}
static void e_begin(void) {
  float m[16] = { 0 };
  fit();
  glViewport(0, 0, g_pw, g_ph);
  /* deitado (botao a direita): x da tela = g_pw - y do jogo, y da tela = x do jogo */
  if (g_rot) { m[1] = -2 * g_sc / g_ph; m[4] = -2 * g_sc / g_pw; m[12] = 1 - 2 * g_oy / g_pw; m[13] = 1 - 2 * g_ox / g_ph; }
  else { m[0] = 2 * g_sc / g_pw; m[5] = -2 * g_sc / g_ph; m[12] = 2 * g_ox / g_pw - 1; m[13] = 1 - 2 * g_oy / g_ph; }
  m[15] = 1;                                         /* z = 0: o jogo desenha na ordem, sem profundidade */
  glMatrixMode(GL_PROJECTION); glLoadMatrixf(m); glMatrixMode(GL_MODELVIEW); glLoadIdentity();
  glDisable(GL_DEPTH_TEST); glDisable(GL_CULL_FACE); glDisable(GL_TEXTURE_2D); g_tx = false; g_cur = NULL;
  glEnableClientState(GL_VERTEX_ARRAY); glEnableClientState(GL_COLOR_ARRAY); glEnableClientState(GL_TEXTURE_COORD_ARRAY);
  glDisable(GL_SCISSOR_TEST); glClearColor(0, 0, 0, 1); glClear(GL_COLOR_BUFFER_BIT);
  glEnable(GL_SCISSOR_TEST); full_scissor(); g_sci = false;
}
static void e_clear(uint32_t c, bool color, bool depth) {
  (void)depth; if (!color) return;
  glClearColor((c & 255) / 255.f, (c >> 8 & 255) / 255.f, (c >> 16 & 255) / 255.f, 1); glClear(GL_COLOR_BUFFER_BIT);
}
static void e_sc(bool en, int x, int y, int w, int h) {
  if (!en) { if (g_sci) full_scissor(); g_sci = false; return; }
  g_sci = true;
  if (x < 0) { w += x; x = 0; } if (y < 0) { h += y; y = 0; }
  if (x + w > GS_W) w = GS_W - x; if (y + h > GS_H) h = GS_H - y; if (w < 0) w = 0; if (h < 0) h = 0;
  int sx = (int)(g_ox + x * g_sc), sy = (int)(g_oy + y * g_sc), sw = (int)(w * g_sc + .5f), sh = (int)(h * g_sc + .5f);
  if (g_rot) glScissor(g_pw - sy - sh, g_ph - sx - sw, sh, sw); else glScissor(sx, g_ph - sy - sh, sw, sh);
}
static void e_bl(bool en, GLenum s, GLenum d) { if (en) { glEnable(GL_BLEND); glBlendFunc(s, d); } else glDisable(GL_BLEND); }
static void e_tb(void *h, bool lin, bool rep);
static void bind(GLuint id) { if (id != g_bound) { glBindTexture(GL_TEXTURE_2D, id); g_bound = id; } }
/* RGBA de 16 bits (4444): metade da memoria; com ate 16 tons por canal a diferenca some na tela do iPhone antigo. */
static void *e_tc(const GLTexImage *i) {
  size_t n = (size_t)i->pw * i->ph, k;
  ETex *t = calloc(1, sizeof *t); if (!t) return NULL;
  for (k = 0; k < n; k++) if ((i->idx ? i->clut[i->idx[k]] : i->data[k]) >> 24) break;
  if (k == n) { t->blank = true; return t; }
#ifdef _WIN32
  uint32_t *d = malloc(n * 4); if (!d) { free(t); return NULL; }
  for (k = 0; k < n; k++) d[k] = i->idx ? i->clut[i->idx[k]] : i->data[k];
  const GLenum type = GL_UNSIGNED_BYTE;
#else
  uint16_t *d = malloc(n * 2); if (!d) { free(t); return NULL; }
  for (k = 0; k < n; k++) { uint32_t c = i->idx ? i->clut[i->idx[k]] : i->data[k];
    d[k] = (uint16_t)((c & 0xF0) << 8 | (c >> 12 & 0xF) << 8 | (c >> 20 & 0xF) << 4 | c >> 28); }
  const GLenum type = 0x8033;                        /* GL_UNSIGNED_SHORT_4_4_4_4 */
#endif
  glGenTextures(1, &t->id); bind(t->id); glPixelStorei(0x0CF5, 1);   /* GL_UNPACK_ALIGNMENT */
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, i->pw, i->ph, 0, GL_RGBA, type, d); free(d);
  t->lin = t->rep = -1;
  return t;
}
static void e_td(void *h) {
  ETex *t = h; if (!t) return;
  if (g_cur == t) g_cur = NULL;
  if (t->id) { glDeleteTextures(1, &t->id); if (g_bound == t->id) g_bound = 0; }
  free(t);
}
static void params(int lin, int rep) {
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, lin ? GL_LINEAR : GL_NEAREST); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, lin ? GL_LINEAR : GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, rep ? GL_REPEAT : GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, rep ? GL_REPEAT : GL_CLAMP_TO_EDGE);
}
static void e_tb(void *h, bool lin, bool rep) {
  ETex *t = g_cur = h; if (!t || t->blank) return;
  bind(t->id);
  if (t->lin != lin || t->rep != rep) { params(lin, rep); t->lin = lin; t->rep = rep; }
}
static void draw(GLenum m, const GLVertex *v, int n, bool tex) {
  if (tex != g_tx) { if (tex) glEnable(GL_TEXTURE_2D); else glDisable(GL_TEXTURE_2D); g_tx = tex; }
  glVertexPointer(2, GL_FLOAT, sizeof *v, &v->x); glColorPointer(4, GL_UNSIGNED_BYTE, sizeof *v, &v->color); glTexCoordPointer(2, GL_FLOAT, sizeof *v, &v->u);
  glDrawArrays(m, 0, n);
}
static void e_dr(GLenum m, const GLVertex *v, int n, bool textured) {
  if (n < 1 || (textured && g_cur && g_cur->blank)) return;
  draw(m, v, n, textured && g_cur);
}
/* quadro de video: textura 512x512 propria */
static void e_blit(const uint32_t *px, int w, int h) {
  if (!px || w > 512 || h > 512) return;
  static uint32_t *b; if (!b && !(b = calloc(512 * 512, 4))) return;
  for (int y = 0; y < h; y++) memcpy(b + y * 512, px + y * w, (size_t)w * 4);
  if (!g_video) glGenTextures(1, &g_video);
  bind(g_video); glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 512, 512, 0, GL_RGBA, GL_UNSIGNED_BYTE, b); params(1, 0);
  float u = w / 512.f, t = h / 512.f, W = (float)GS_W, H = (float)GS_H;
  GLVertex v[4] = { { 0, 0, ~0u, 0, 0, 0 }, { u, 0, ~0u, W, 0, 0 }, { 0, t, ~0u, 0, H, 0 }, { u, t, ~0u, W, H, 0 } };
  glDisable(GL_BLEND); full_scissor(); draw(GL_TRIANGLE_STRIP, v, 4, true); g_cur = NULL;
}
static GLBackend B = { e_init, e_nop, e_begin, e_nop, e_clear, e_sc, e_bl, e_tc, e_td, e_tb, e_dr, false, e_blit };
const GLBackend *gles_backend_es1(void) { return &B; }
#endif
