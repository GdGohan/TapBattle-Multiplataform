/* gles_stereo.c - profundidade por camada (estereo) sobre qualquer backend GL do port.
 *
 * O jogo e 2D em camadas (fundo distante / meio / chao, lutadores, efeitos, HUD). O laco de desenho do jogo informa a
 * camada de cada objeto (Stereo.layer(prio) -> gles_stereo_set_depth); este embrulho grava os comandos do quadro com a
 * profundidade corrente e, no end(), repete o quadro uma vez por olho deslocando cada desenho na horizontal conforme a
 * profundidade (positivo = atras da tela). Nada muda na logica do jogo (o DrawExec roda uma vez so por quadro).
 *
 * Camadas mais ao fundo tambem sao ampliadas um pouco em volta do centro, para o deslocamento nao abrir faixa vazia nas
 * bordas da tela. No 3DS (GLES_STEREO_NATIVE) nao ha embrulho: gles_c3d.c guarda gles_stereo_depth() em cada comando. */
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "gles_backend.h"
#include "gles_stereo.h"

static float g_zoom = 1.f, g_ox, g_oy; static bool g_world, g_wrapped;
#define SPLIT (g_mode == GLES_STEREO_VR || g_mode == GLES_STEREO_SBS)
enum { C_CLEAR, C_SCISSOR, C_BLEND, C_BIND, C_DRAW };
typedef struct {
  int kind; float depth; bool fill, world;
  union {
    struct { uint32_t abgr; bool color, depth; } clear;
    struct { bool en; int x, y, w, h; } sc;
    struct { bool en; GLenum s, d; } bl;
    struct { void *h; bool lin, rep; } bind;
    struct { GLenum mode; int first, n; bool tex; } draw;
  } u;
} Cmd;

static const GLBackend *R;                 /* backend real */
static GLBackend W;                        /* embrulho */
static int g_mode, g_want, g_fbW, g_fbH;
static float g_px = 8.f;                   /* deslocamento maximo (olho a olho) em px de uma tela de 480 de largura */
static float g_depth; static bool g_fill;
static Cmd *g_cmd; static int g_ncmd, g_ccap;
static GLVertex *g_v; static int g_nv, g_vcap;
static GLVertex *g_tmp; static int g_tcap;
static void **g_kill; static int g_nkill, g_kcap;
static bool g_blEn, g_scEn; static GLenum g_blS = GL_ONE, g_blD = GL_ZERO; static int g_sc[4];

static Cmd *push(int kind) {
  if (g_ncmd == g_ccap) { g_ccap = g_ccap ? g_ccap * 2 : 1024; g_cmd = realloc(g_cmd, (size_t)g_ccap * sizeof *g_cmd); }
  Cmd *c = &g_cmd[g_ncmd++]; memset(c, 0, sizeof *c); c->kind = kind; c->depth = g_depth; c->fill = g_fill; c->world = g_world && !g_fill; return c;
}

void gles_stereo_set_depth(float d) { g_depth = d; }
float gles_stereo_depth(void) { return g_depth; }
const GLBackend *gles_stereo_real(void) { return g_gl_backend == &W ? R : g_gl_backend; }
void gles_stereo_fill(bool on) { g_fill = on; }
float gles_stereo_depth_for_prio(int prio) {
  /* mapa medido numa luta (TCB_OBJDUMP): 12/13/14 = fundo distante/meio/chao (paralaxe 1/3, 1/2, 1), 15..17 = efeitos no chao,
   * 126..150 = lutadores e seus efeitos, 299..438 = HUD/paineis da luta, >= 8192 = menus. */
  if (prio < 0) return 0.f;
  if (prio <= 12) return 1.0f;
  if (prio == 13) return 0.7f;
  if (prio == 14) return 0.4f;
  if (prio < 100) return 0.3f;
  if (prio < 299) return 0.f;
  if (prio < 8192) return -0.12f;
  return 0.f;
}
bool gles_stereo_active(void) { return g_mode != GLES_STEREO_OFF || g_wrapped; }
void gles_stereo_set_view(float zoom, float ox, float oy) { g_zoom = zoom < 0.3f ? 0.3f : zoom; g_ox = ox; g_oy = oy; }
void gles_stereo_set_world(bool on) { g_world = on; }
bool gles_stereo_world(void) { return g_world; }
int gles_stereo_mode(void) { return g_want; }
void gles_stereo_set_mode(int mode) { g_want = mode; }
void gles_stereo_set_strength(float px) { if (px >= 0.f) g_px = px; }
float gles_stereo_strength(void) { return g_px; }
float gles_stereo_fill_aspect(float normal) { return g_mode == GLES_STEREO_VR ? normal * 0.5f : normal; }
void gles_stereo_unmap(float *x, float *y, float w, float h) {
  if (g_mode != GLES_STEREO_VR && g_mode != GLES_STEREO_SBS) return;
  float half = w * 0.5f; if (*x >= half) *x -= half;
  *x *= 2.f;
  if (g_mode == GLES_STEREO_VR) *y = (*y - h * 0.5f) * 2.f + h * 0.5f;
}

void *gles_tex_from_abgr(const uint32_t *px, int w, int h, float *su, float *sv) {
  if (!g_gl_backend || !px || w < 1 || h < 1 || w > 512 || h > 512) return NULL;
  GLTexImage im; memset(&im, 0, sizeof im); im.w = w; im.h = h; im.pw = im.ph = 8;
  while (im.pw < w) im.pw <<= 1; while (im.ph < h) im.ph <<= 1;
  im.data = (uint32_t *)malloc((size_t)im.pw * im.ph * 4); if (!im.data) return NULL;
  for (int y = 0; y < im.ph; y++) {                       /* repete a ultima linha/coluna: o filtro linear nao puxa preto na borda */
    uint32_t *d = im.data + (size_t)y * im.pw; const uint32_t *s = px + (size_t)(y < h ? y : h - 1) * w;
    memcpy(d, s, (size_t)w * 4); for (int x = w; x < im.pw; x++) d[x] = s[w - 1];
  }
  void *t = g_gl_backend->tex_create(&im); free(im.data);
  *su = (float)w / (float)im.pw; *sv = (float)h / (float)im.ph;
  return t;
}

static bool w_init(int w, int h) { g_fbW = w; g_fbH = h; return R->init(w, h); }
static void w_shutdown(void) { R->shutdown(); }
static void w_begin(void) { g_ncmd = 0; g_nv = 0; g_depth = 0.f; g_fill = false; g_world = false; R->begin(); }
static void w_clear(uint32_t abgr, bool color, bool depth) { Cmd *c = push(C_CLEAR); c->u.clear.abgr = abgr; c->u.clear.color = color; c->u.clear.depth = depth; }
static void w_scissor(bool en, int x, int y, int w, int h) {
  g_scEn = en; g_sc[0] = x; g_sc[1] = y; g_sc[2] = w; g_sc[3] = h;
  Cmd *c = push(C_SCISSOR); c->u.sc.en = en; c->u.sc.x = x; c->u.sc.y = y; c->u.sc.w = w; c->u.sc.h = h;
}
static void w_blend(bool en, GLenum s, GLenum d) { g_blEn = en; g_blS = s; g_blD = d; Cmd *c = push(C_BLEND); c->u.bl.en = en; c->u.bl.s = s; c->u.bl.d = d; }
static void *w_tex_create(const GLTexImage *img) { return R->tex_create(img); }
static void w_tex_destroy(void *h) {          /* o quadro gravado ainda pode usar a textura: destroi no fim */
  if (!h) return;
  if (g_nkill == g_kcap) { g_kcap = g_kcap ? g_kcap * 2 : 64; g_kill = realloc(g_kill, (size_t)g_kcap * sizeof *g_kill); }
  g_kill[g_nkill++] = h;
}
static void w_tex_bind(void *h, bool lin, bool rep) { Cmd *c = push(C_BIND); c->u.bind.h = h; c->u.bind.lin = lin; c->u.bind.rep = rep; }
static void w_draw(GLenum mode, const GLVertex *v, int n, bool tex) {
  if (n <= 0) return;
  if (g_nv + n > g_vcap) { while (g_nv + n > g_vcap) g_vcap = g_vcap ? g_vcap * 2 : 8192; g_v = realloc(g_v, (size_t)g_vcap * sizeof *g_v); }
  memcpy(g_v + g_nv, v, (size_t)n * sizeof *v);
  Cmd *c = push(C_DRAW); c->u.draw.mode = mode; c->u.draw.first = g_nv; c->u.draw.n = n; c->u.draw.tex = tex; g_nv += n;
}
/* Video em tela cheia: vira uma textura desenhada nos dois olhos (o blit do backend cobriria a tela inteira de uma vez). */
static void w_blit(const uint32_t *px, int w, int h) {
  float su, sv; void *t = gles_tex_from_abgr(px, w, h, &su, &sv); if (!t) return;
  bool be = g_blEn, se = g_scEn; GLenum bs = g_blS, bd = g_blD; int sc[4]; memcpy(sc, g_sc, sizeof sc);
  GLVertex v[4]; memset(v, 0, sizeof v);
  for (int i = 0; i < 4; i++) { v[i].color = 0xFFFFFFFFu; v[i].u = (i & 1) ? su : 0.f; v[i].v = (i & 2) ? sv : 0.f; v[i].x = (i & 1) ? (float)g_fbW : 0.f; v[i].y = (i & 2) ? (float)g_fbH : 0.f; }
  g_world = false; w_scissor(false, 0, 0, g_fbW, g_fbH); w_blend(false, GL_ONE, GL_ZERO); w_tex_bind(t, true, false); w_draw(GL_TRIANGLE_STRIP, v, 4, true);
  w_blend(be, bs, bd); w_scissor(se, sc[0], sc[1], sc[2], sc[3]); w_tex_destroy(t);
}

static void replay(int eye) {
  const bool split = SPLIT;
  const int half = split ? g_fbW / 2 : g_fbW, ex = eye ? half : 0;
  const float xk = split ? 0.5f : 1.f;
  const bool vr = g_mode == GLES_STEREO_VR;
  const float cx = (float)g_fbW * 0.5f, cy = (float)g_fbH * 0.5f;
  bool scEn = false, fill = false, world = false; int sx = 0, sy = 0, sw = g_fbW, sh = g_fbH;
  #define EYE_SCISSOR() do { \
    int x0 = ex, x1 = ex + half, y0 = 0, y1 = g_fbH; \
    if (vr && !fill) { y0 = g_fbH / 4; y1 = g_fbH - y0; } \
    if (scEn && !fill && !world) { int a = ex + (int)(sx * xk), b = ex + (int)((sx + sw) * xk), c0 = sy, c1 = sy + sh; \
      if (vr) { c0 = (int)(cy + (c0 - cy) * .5f); c1 = (int)(cy + (c1 - cy) * .5f); } \
      if (a > x0) x0 = a; if (b < x1) x1 = b; if (c0 > y0) y0 = c0; if (c1 < y1) y1 = c1; } \
    if (x1 < x0) x1 = x0; if (y1 < y0) y1 = y0; \
    R->scissor(true, x0, y0, x1 - x0, y1 - y0); } while (0)
  EYE_SCISSOR();
  for (int i = 0; i < g_ncmd; i++) {
    Cmd *c = &g_cmd[i];
    switch (c->kind) {
      case C_CLEAR: if (eye == 0 || !c->u.clear.color) R->clear(c->u.clear.abgr, c->u.clear.color, c->u.clear.depth); break;   /* o clear pega a tela toda: so no 1o olho */
      case C_SCISSOR: scEn = c->u.sc.en; sx = c->u.sc.x; sy = c->u.sc.y; sw = c->u.sc.w; sh = c->u.sc.h; EYE_SCISSOR(); break;
      case C_BLEND: R->blend(c->u.bl.en, c->u.bl.s, c->u.bl.d); break;
      case C_BIND: R->tex_bind(c->u.bind.h, c->u.bind.lin, c->u.bind.rep); break;
      case C_DRAW: {
        int n = c->u.draw.n;
        if (c->fill != fill || c->world != world) { fill = c->fill; world = c->world; EYE_SCISSOR(); }
        if (n > g_tcap) { g_tcap = n * 2; g_tmp = realloc(g_tmp, (size_t)g_tcap * sizeof *g_tmp); }
        memcpy(g_tmp, g_v + c->u.draw.first, (size_t)n * sizeof *g_tmp);
        float shift = g_px * (float)g_fbW / 480.f * 0.5f * c->depth * (eye ? 1.f : -1.f);
        if (!split) shift = 0.f;
        float s = split && c->depth > 0.f ? 1.f + c->depth * g_px / 480.f : 1.f;   /* amplia o fundo: sem faixa vazia na borda */
        float ys = vr && !fill ? s * 0.5f : s;
        float z = world ? g_zoom : 1.f, mx = world ? g_ox * (float)g_fbW : 0.f, my = world ? g_oy * (float)g_fbH : 0.f;
        for (int k = 0; k < n; k++) {
          if (world) { g_tmp[k].x = cx + (g_tmp[k].x - cx) * z + mx; g_tmp[k].y = cy + (g_tmp[k].y - cy) * z + my; }
          g_tmp[k].x = (cx + (g_tmp[k].x - cx) * s + shift) * xk + (float)ex;
          if (ys != 1.f) g_tmp[k].y = cy + (g_tmp[k].y - cy) * ys;
        }
        R->draw(c->u.draw.mode, g_tmp, n, c->u.draw.tex);
        break;
      }
    }
  }
  #undef EYE_SCISSOR
}

static void w_end(void) {
  replay(0); if (SPLIT) replay(1);
  R->scissor(g_scEn, g_sc[0], g_sc[1], g_sc[2], g_sc[3]);
  R->end();
  for (int i = 0; i < g_nkill; i++) R->tex_destroy(g_kill[i]);
  g_nkill = 0;
}

void gles_stereo_sync(int w, int h) {
  const bool want = g_want == GLES_STEREO_VR || g_want == GLES_STEREO_SBS || (g_want == GLES_STEREO_OFF && g_zoom != 1.f);
  if (g_want == g_mode && want == g_wrapped) return;
  if (g_wrapped) {                                                              /* volta ao backend real */
    for (int i = 0; i < g_nkill; i++) R->tex_destroy(g_kill[i]);
    g_nkill = 0; g_gl_backend = R;
  }
  g_mode = g_want; g_depth = 0.f; g_fill = false; g_world = false; g_wrapped = want;
  if (!want) return;
  R = g_gl_backend; g_fbW = w; g_fbH = h; g_scEn = false; g_sc[0] = g_sc[1] = 0; g_sc[2] = w; g_sc[3] = h;
  W = *R;
  W.init = w_init; W.shutdown = w_shutdown; W.begin = w_begin; W.end = w_end; W.clear = w_clear; W.scissor = w_scissor;
  W.blend = w_blend; W.tex_create = w_tex_create; W.tex_destroy = w_tex_destroy; W.tex_bind = w_tex_bind; W.draw = w_draw;
  W.blit = w_blit;
  g_gl_backend = &W;
}
