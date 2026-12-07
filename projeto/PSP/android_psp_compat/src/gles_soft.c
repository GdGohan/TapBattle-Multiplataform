/* gles_soft.c - backend GL por software (rasteriza triangulos num framebuffer 480x272 ABGR).
 * Usado pelo harness do PC (test/host_game.c) e pela versao SDL2 (src/sdl_main.c), em qualquer plataforma
 * sem o GU do PSP. Extraido de test/host_game.c na rodada 11. */
#ifndef __PSP__
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "android_psp.h"
#include "gles_backend.h"
#include "gles_soft.h"

/* ---------------- backend de software ---------------- */
/* Framebuffer ABGR como no GU. Tamanho em tempo de execucao (gles_soft_set_scale): 480x272 x escala. */
#if defined(TCB_NDS)
/* NDS/DSi: renderiza direto em 256x144 (16:9, cabe na tela de 256x192 com barras): ~5x menos pixels e 375 KB a menos de RAM. */
#define NDS_W 256
#define NDS_H 144
int gs_w = NDS_W, gs_h = NDS_H;
static uint32_t gs_fb_static[NDS_W * NDS_H];
#else
int gs_w = GS_BASE_W, gs_h = GS_BASE_H;
static uint32_t gs_fb_static[GS_BASE_W * GS_BASE_H];
#endif
uint32_t *gs_fb = gs_fb_static;
#define FW gs_w
#define FH gs_h
/* Textura do rasterizador: RGBA completo (px) ou, se o core a compactou (CLUT8, ver gles_core.c), so indices + paleta:
 * 1 byte/pixel em vez de 4 (essencial nos consoles SDL com pouca RAM: PS2 32 MB, Dreamcast 16 MB). */
typedef struct { uint32_t *px; uint8_t *idx; uint32_t clut[256]; int pw, ph; } SwTex;
#define SW_TEXEL(T, i) ((T)->idx ? (T)->clut[(T)->idx[i]] : (T)->px[i])
static SwTex *g_tex; static bool g_lin, g_rep, g_bl; static GLenum g_bs, g_bd;
static int scx0 = 0, scy0 = 0, scx1 = GS_BASE_W, scy1 = GS_BASE_H;
long g_draws, g_tris; int g_traceThisFrame;

static bool s_init(int w, int h) { (void)w; (void)h; return true; }
static void s_nop(void) {}
static void s_clear(uint32_t c, bool color, bool depth) { (void)depth; if (color) for (int i = 0; i < FW * FH; i++) gs_fb[i] = c; }
static void s_sc(bool e, int x, int y, int w, int h) {
  if (!e) { scx0 = 0; scy0 = 0; scx1 = FW; scy1 = FH; return; }
  scx0 = x < 0 ? 0 : x; scy0 = y < 0 ? 0 : y; scx1 = x + w > FW ? FW : x + w; scy1 = y + h > FH ? FH : y + h;
}
static void s_bl(bool e, GLenum s, GLenum d) { g_bl = e; g_bs = s; g_bd = d; }
long g_texn; size_t g_pspTexBytes, g_hostTexBytes, g_t8, g_blank;
static void *s_tc(const GLTexImage *i0) {
  GLTexImage ex; const GLTexImage *i = i0; uint32_t *exp = NULL; size_t clutBytes = 0;
  /* Estatisticas/diagnostico (varredura de todos os texels + memset de 64 KB + getenv): so no harness (sem AP_SDL) ou sob demanda
   * (HOST_STATS/HOST_COLORS/HOST_TRACE_GL/HOST_DUMP_TEX). No jogo cada textura criada custa so a copia. */
  static int stats = -1;
  if (stats < 0) {
#ifdef AP_SDL
    stats = getenv("HOST_STATS") || getenv("HOST_COLORS") || getenv("HOST_TRACE_GL") || getenv("HOST_DUMP_TEX");
#else
    stats = 1;
#endif
  }
  if (i0->idx && stats) {                                 /* compactada: expande para ABGR (o host so mede o que o PSP gastaria) */
    size_t nn0 = (size_t)i0->pw * i0->ph; exp = malloc(nn0 * 4); ex = *i0;
    for (size_t k = 0; k < nn0; k++) exp[k] = i0->clut[i0->idx[k]];
    ex.data = exp; i = &ex; clutBytes = 1;
  }
  g_texn++; if (stats && getenv("HOST_TRACE_GL")) { long nz = 0; for (int k = 0; k < i->pw * i->ph; k++) if (i->data[k] >> 24) nz++; Log_ef("gl", "tex_create %dx%d (pot %dx%d) opaque=%ld", i->w, i->h, i->pw, i->ph, nz); }
  if (stats) { static unsigned char seen[65536]; memset(seen, 0, sizeof seen); long u = 0, op = 0; size_t nn = (size_t)i->pw * i->ph;
    for (size_t k = 0; k < nn; k++) { uint32_t c = i->data[k]; unsigned q = ((c >> 4) & 0xF) | ((c >> 8) & 0xF0) | ((c >> 12) & 0xF00) | ((c >> 16) & 0xF000); if (!seen[q]) { seen[q] = 1; u++; } if (c >> 24) op++; }
    g_pspTexBytes += clutBytes ? nn + 512 : nn * 2; g_hostTexBytes += nn * 4; if (u <= 256) g_t8 += nn; if (op == 0) g_blank += nn * 2;
    if (getenv("HOST_COLORS")) Log_ef("tex", "%dx%d cores4444=%ld alfa>0=%ld", i->pw, i->ph, u, op); }
  SwTex *t = calloc(1, sizeof *t); size_t n = (size_t)i->pw * i->ph; t->pw = i->pw; t->ph = i->ph;
  if (i0->idx) { t->idx = malloc(n); memcpy(t->idx, i0->idx, n); memcpy(t->clut, i0->clut, (size_t)(i0->nclut < 256 ? i0->nclut : 256) * 4); }
  else { t->px = malloc(n * 4); memcpy(t->px, i->data, n * 4); }
  if (stats && getenv("HOST_DUMP_TEX")) {          /* textura sobre magenta (para ver o alfa) */
    char p[256]; snprintf(p, sizeof p, "%s/tex%03ld_%dx%d.ppm", getenv("HOST_SHOT_DIR") ? getenv("HOST_SHOT_DIR") : ".", g_texn, i->pw, i->ph);
    FILE *f = fopen(p, "wb"); if (f) { fprintf(f, "P6\n%d %d\n255\n", i->pw, i->ph);
      for (size_t k = 0; k < n; k++) { uint32_t c = i->data[k]; unsigned a = c >> 24; uint8_t px[3] = { (uint8_t)(((c & 0xFF) * a + 255 * (255 - a)) / 255), (uint8_t)((((c >> 8) & 0xFF) * a) / 255), (uint8_t)((((c >> 16) & 0xFF) * a + 255 * (255 - a)) / 255) }; fwrite(px, 1, 3, f); }
      fclose(f); }
  }
  free(exp);
  return t;
}
static void s_td(void *h) { SwTex *t = h; if (t) { free(t->px); free(t->idx); free(t); } }
static void s_tb(void *h, bool l, bool r) { g_tex = h; g_lin = l; g_rep = r; }

static inline float fac(GLenum f, float sa, float da, float sc, float dc, bool src) {
  switch (f) {
    case GL_ZERO: return 0; case GL_ONE: return 1;
    case GL_SRC_ALPHA: return sa; case GL_ONE_MINUS_SRC_ALPHA: return 1 - sa;
    case GL_DST_ALPHA: return da;
    case GL_SRC_COLOR: return sc; case GL_ONE_MINUS_SRC_COLOR: return 1 - sc;
    case GL_DST_COLOR: return dc;
    default: (void)src; return 1;
  }
}
static void plot(int x, int y, float r, float g, float b, float a) {
  uint32_t *p = &gs_fb[y * FW + x];
  if (g_bl) {
    float dr = (*p & 0xFF) / 255.f, dg = ((*p >> 8) & 0xFF) / 255.f, db = ((*p >> 16) & 0xFF) / 255.f, da = (*p >> 24) / 255.f;
    float rr = r * fac(g_bs, a, da, r, dr, 1) + dr * fac(g_bd, a, da, r, dr, 0);
    float gg = g * fac(g_bs, a, da, g, dg, 1) + dg * fac(g_bd, a, da, g, dg, 0);
    float bb = b * fac(g_bs, a, da, b, db, 1) + db * fac(g_bd, a, da, b, db, 0);
    r = rr; g = gg; b = bb; a = 1;
  }
  if (r > 1) r = 1; if (g > 1) g = 1; if (b > 1) b = 1; if (r < 0) r = 0; if (g < 0) g = 0; if (b < 0) b = 0;
  *p = 0xFF000000u | ((uint32_t)(b * 255) << 16) | ((uint32_t)(g * 255) << 8) | (uint32_t)(r * 255);
}
#define DIV255(x) ((((x) + 128u) * 257u) >> 16)   /* arredondado, exato para 0..65025 */
/* Alfa do framebuffer: sempre cheio, menos sobre o fundo transparente do visor de VR (tcb_camera.c limpa com alfa 0), onde acumula
 * para a sombra e os efeitos deixarem ver a camera. add = mistura aditiva (so soma luz, nao cobre). */
#ifdef _WIN32
static inline uint32_t dst_alpha(uint32_t d, unsigned al, bool add) {
  unsigned da = d >> 24; if (da == 255) return 0xFF000000u;
  return (uint32_t)(add ? da : al + DIV255(da * (255 - al))) << 24;
}
#else
#define dst_alpha(d, al, add) 0xFF000000u
#endif
static inline int ffloor(float x) { int i = (int)x; return i - (x < (float)i); }
/* Rasterizador por varredura: equacoes de aresta lineares, intervalo [klo,khi] exato por linha (sem testar pixel a pixel),
 * gradientes de cor/UV e caminhos rapidos de mistura (nenhuma, SRC_ALPHA/1-SRC_ALPHA, ONE/1-SRC_ALPHA). */
static void tri(const GLVertex *a, const GLVertex *b, const GLVertex *c, bool tex) {
  g_tris++;
  float area = (b->x - a->x) * (c->y - a->y) - (c->x - a->x) * (b->y - a->y);
  if (fabsf(area) < 1e-6f) return;
  float minx = fminf(a->x, fminf(b->x, c->x)), maxx = fmaxf(a->x, fmaxf(b->x, c->x));
  float miny = fminf(a->y, fminf(b->y, c->y)), maxy = fmaxf(a->y, fmaxf(b->y, c->y));
  int x0 = (int)floorf(minx), x1 = (int)ceilf(maxx), y0 = (int)floorf(miny), y1 = (int)ceilf(maxy);
  if (x0 < scx0) x0 = scx0; if (y0 < scy0) y0 = scy0; if (x1 > scx1) x1 = scx1; if (y1 > scy1) y1 = scy1;
  if (x0 >= x1 || y0 >= y1) return;
  float inv = 1.f / area;
  float A[3], B[3], C[3];
  A[0] = (b->y - c->y) * inv; B[0] = (c->x - b->x) * inv; C[0] = (b->x * c->y - c->x * b->y) * inv;
  A[1] = (c->y - a->y) * inv; B[1] = (a->x - c->x) * inv; C[1] = (c->x * a->y - a->x * c->y) * inv;
  A[2] = -A[0] - A[1];        B[2] = -B[0] - B[1];        C[2] = 1.f - C[0] - C[1];
  #define CH(v, s) ((((v)->color >> (s)) & 0xFF) / 255.f)
  float ca[4] = { CH(a, 0), CH(a, 8), CH(a, 16), CH(a, 24) }, cb[4] = { CH(b, 0), CH(b, 8), CH(b, 16), CH(b, 24) }, cc[4] = { CH(c, 0), CH(c, 8), CH(c, 16), CH(c, 24) };
  bool constc = a->color == b->color && b->color == c->color;
  float dcol[4], c0[4];
  float du = A[0] * a->u + A[1] * b->u + A[2] * c->u, dv = A[0] * a->v + A[1] * b->v + A[2] * c->v;
  for (int i = 0; i < 4; i++) dcol[i] = A[0] * ca[i] + A[1] * cb[i] + A[2] * cc[i];
  SwTex *T = (tex && g_tex) ? g_tex : NULL;
  int mode = !g_bl ? 0 : (g_bs == GL_SRC_ALPHA && g_bd == GL_ONE_MINUS_SRC_ALPHA) ? 1 : (g_bs == GL_ONE && g_bd == GL_ONE_MINUS_SRC_ALPHA) ? 2 : (g_bs == GL_SRC_ALPHA && g_bd == GL_ONE) ? 4 : 3;   /* 4 = aditivo (efeitos) */
  for (int y = y0; y < y1; y++) {
    float py = y + .5f, px0 = x0 + .5f, w[3]; int klo = 0, khi = x1 - x0 - 1; bool empty = false;
    for (int i = 0; i < 3; i++) {
      w[i] = A[i] * px0 + B[i] * py + C[i];
      /* Quociente limitado: com A[i] ~ 1e-9 (aresta horizontal que sobra como residuo de arredondamento) -w/A passava de INT_MAX,
       * (int) virava INT_MIN e a linha inteira era descartada (cunha faltando no triangulo, ex.: titulo). */
      if (A[i] > 1e-12f) { float q = -w[i] / A[i]; if (q > 1e6f) q = 1e6f; else if (q < -1e6f) q = -1e6f; int k = (int)ceilf(q); if (k > klo) klo = k; }
      else if (A[i] < -1e-12f) { float q = -w[i] / A[i]; if (q > 1e6f) q = 1e6f; else if (q < -1e6f) q = -1e6f; int k = (int)floorf(q); if (k < khi) khi = k; }
      else if (w[i] < 0) empty = true;
    }
    if (empty || klo > khi) continue;
    /* Caminho rapido inteiro: cor constante + mistura SRC_ALPHA/1-SRC_ALPHA ou ONE/1-SRC_ALPHA (quase todo sprite/UI).
     * Sem float por pixel; textura potencia de 2 (mascara em vez de modulo). Resultado igual ao caminho float (+-1/255). */
    if (constc && (mode == 0 || mode == 1 || mode == 2 || mode == 4) && (!T || ((T->pw & (T->pw - 1)) == 0 && (T->ph & (T->ph - 1)) == 0))) {
      float fw0 = w[0], fw1 = w[1], fw2 = w[2];
      float fu = fw0 * a->u + fw1 * b->u + fw2 * c->u, fv = fw0 * a->v + fw1 * b->v + fw2 * c->v;
      int cr = a->color & 0xFF, cg = (a->color >> 8) & 0xFF, cb2 = (a->color >> 16) & 0xFF, caa = (a->color >> 24) & 0xFF;
      bool white = (cr == 255 && cg == 255 && cb2 == 255);
      long long fx = 0, fy = 0, dfx = 0, dfy = 0; int pwm = 0, phm = 0, pw = 0, ph = 0; const uint32_t *tp = NULL; const uint8_t *ip = NULL; const uint32_t *cl = NULL;
      if (T) { pw = T->pw; ph = T->ph; pwm = pw - 1; phm = ph - 1; tp = T->px; ip = T->idx; cl = T->clut;
        fx = (long long)((fu + du * klo) * (float)pw * 65536.f); fy = (long long)((fv + dv * klo) * (float)ph * 65536.f);
        dfx = (long long)(du * (float)pw * 65536.f); dfy = (long long)(dv * (float)ph * 65536.f); }
      uint32_t *p = &gs_fb[y * FW + x0 + klo];
      for (int k = klo; k <= khi; k++, p++, fx += dfx, fy += dfy) {
        uint32_t t = 0xFFFFFFFFu;
        if (T) {
          int tx = (int)(fx >> 16), ty = (int)(fy >> 16);
          if (g_rep) { tx &= pwm; ty &= phm; } else { if (tx < 0) tx = 0; else if (tx > pwm) tx = pwm; if (ty < 0) ty = 0; else if (ty > phm) ty = phm; }
          t = ip ? cl[ip[ty * pw + tx]] : tp[ty * pw + tx];
        }
        if (mode == 0) {                                  /* sem mistura: grava opaco (como plot(): ignora o alfa) */
          unsigned r0 = t & 0xFF, g0 = (t >> 8) & 0xFF, b0 = (t >> 16) & 0xFF;
          if (!white) { r0 = DIV255(r0 * cr); g0 = DIV255(g0 * cg); b0 = DIV255(b0 * cb2); }
          *p = 0xFF000000u | (b0 << 16) | (g0 << 8) | r0; continue;
        }
        unsigned ta = t >> 24; if (!ta) continue;
        unsigned al = caa == 255 ? ta : DIV255(ta * caa); if (!al) continue;
        unsigned sr = t & 0xFF, sg = (t >> 8) & 0xFF, sb = (t >> 16) & 0xFF; uint32_t oa = dst_alpha(*p, al, mode == 4);
        if (!white) { sr = DIV255(sr * cr); sg = DIV255(sg * cg); sb = DIV255(sb * cb2); }
        if (mode == 1) {
          if (al == 255) { *p = 0xFF000000u | (sb << 16) | (sg << 8) | sr; continue; }
          uint32_t d = *p; unsigned ia = 255 - al;
          sr = DIV255(sr * al + (d & 0xFF) * ia); sg = DIV255(sg * al + ((d >> 8) & 0xFF) * ia); sb = DIV255(sb * al + ((d >> 16) & 0xFF) * ia);
        } else if (mode == 4) {                           /* aditivo: src*alfa + destino, saturado */
          uint32_t d = *p;
          sr = DIV255(sr * al) + (d & 0xFF); sg = DIV255(sg * al) + ((d >> 8) & 0xFF); sb = DIV255(sb * al) + ((d >> 16) & 0xFF);
          if (sr > 255) sr = 255; if (sg > 255) sg = 255; if (sb > 255) sb = 255;
        } else {
          uint32_t d = *p; unsigned ia = 255 - al;
          sr += DIV255((d & 0xFF) * ia); sg += DIV255(((d >> 8) & 0xFF) * ia); sb += DIV255(((d >> 16) & 0xFF) * ia);
          if (sr > 255) sr = 255; if (sg > 255) sg = 255; if (sb > 255) sb = 255;
        }
        *p = oa | (sb << 16) | (sg << 8) | sr;
      }
      continue;
    }
    float w0 = w[0], w1 = w[1], w2 = w[2];
    float u0 = w0 * a->u + w1 * b->u + w2 * c->u, v0 = w0 * a->v + w1 * b->v + w2 * c->v;
    for (int i = 0; i < 4; i++) c0[i] = w0 * ca[i] + w1 * cb[i] + w2 * cc[i];
    uint32_t *row = &gs_fb[y * FW + x0];
    for (int k = klo; k <= khi; k++) {
      float r, g, bl, al;
      if (constc) { r = ca[0]; g = ca[1]; bl = ca[2]; al = ca[3]; }
      else { r = c0[0] + dcol[0] * k; g = c0[1] + dcol[1] * k; bl = c0[2] + dcol[2] * k; al = c0[3] + dcol[3] * k; }
      if (T) {
        float u = u0 + du * k, v = v0 + dv * k;
        int tx = ffloor(u * T->pw), ty = ffloor(v * T->ph);
        if (g_rep) { if ((unsigned)tx >= (unsigned)T->pw) { tx %= T->pw; if (tx < 0) tx += T->pw; } if ((unsigned)ty >= (unsigned)T->ph) { ty %= T->ph; if (ty < 0) ty += T->ph; } }
        else { if (tx < 0) tx = 0; if (ty < 0) ty = 0; if (tx >= T->pw) tx = T->pw - 1; if (ty >= T->ph) ty = T->ph - 1; }
        uint32_t t = SW_TEXEL(T, ty * T->pw + tx);
        r *= (t & 0xFF) * (1.f / 255.f); g *= ((t >> 8) & 0xFF) * (1.f / 255.f); bl *= ((t >> 16) & 0xFF) * (1.f / 255.f); al *= (t >> 24) * (1.f / 255.f);
      }
      uint32_t *p = &row[k];
      if (mode == 0 || mode == 3) { plot((int)(p - gs_fb) % FW, (int)(p - gs_fb) / FW, r, g, bl, al); continue; }
      uint32_t d = *p; float dr = (d & 0xFF) * (1.f / 255.f), dg = ((d >> 8) & 0xFF) * (1.f / 255.f), db = ((d >> 16) & 0xFF) * (1.f / 255.f);
      float rr, gg, bb;
      if (mode == 1) { rr = r * al + dr * (1 - al); gg = g * al + dg * (1 - al); bb = bl * al + db * (1 - al); }
      else           { rr = r + dr * (1 - al);      gg = g + dg * (1 - al);      bb = bl + db * (1 - al); }
      if (rr > 1) rr = 1; if (gg > 1) gg = 1; if (bb > 1) bb = 1; if (rr < 0) rr = 0; if (gg < 0) gg = 0; if (bb < 0) bb = 0;
      *p = dst_alpha(d, (unsigned)((al < 0 ? 0 : al > 1 ? 1 : al) * 255), mode == 4) | ((uint32_t)(bb * 255) << 16) | ((uint32_t)(gg * 255) << 8) | (uint32_t)(rr * 255);
    }
  }
}
static void s_dr(GLenum m, const GLVertex *v, int n, bool t) {
  g_draws++;
  if (g_traceThisFrame) {
    float x0 = 1e9, y0 = 1e9, x1 = -1e9, y1 = -1e9, u0 = 1e9, v0 = 1e9, u1 = -1e9, v1 = -1e9;
    for (int i = 0; i < n; i++) { x0 = fminf(x0, v[i].x); x1 = fmaxf(x1, v[i].x); y0 = fminf(y0, v[i].y); y1 = fmaxf(y1, v[i].y); u0 = fminf(u0, v[i].u); u1 = fmaxf(u1, v[i].u); v0 = fminf(v0, v[i].v); v1 = fmaxf(v1, v[i].v); }
    Log_ef("gl", "draw m=%d n=%d tex=%d %dx%d c0=%08x rect=(%.0f,%.0f)-(%.0f,%.0f) uv=(%.3f,%.3f)-(%.3f,%.3f)", (int)m, n, t, t && g_tex ? g_tex->pw : 0, t && g_tex ? g_tex->ph : 0, n ? v[0].color : 0, x0, y0, x1, y1, u0, v0, u1, v1);
  }
  if (g_traceThisFrame && n <= 12) for (int i = 0; i < n; i++) Log_ef("gl", "  v%d (%.2f,%.2f) uv=(%.4f,%.4f) c=%08x", i, v[i].x, v[i].y, v[i].u, v[i].v, v[i].color);
  if (m == GL_TRIANGLES) for (int i = 0; i + 2 < n; i += 3) tri(&v[i], &v[i + 1], &v[i + 2], t);
  else if (m == GL_TRIANGLE_STRIP) for (int i = 0; i + 2 < n; i++) tri(&v[i], &v[i + 1], &v[i + 2], t);
  else if (m == GL_TRIANGLE_FAN) for (int i = 1; i + 1 < n; i++) tri(&v[0], &v[i], &v[i + 1], t);
  if (g_traceThisFrame && getenv("HOST_TRACE_SHOTS")) {   /* captura apos cada draw do quadro rastreado */
    static int k; char p[512]; snprintf(p, sizeof p, "%s/draw%02d.ppm", getenv("HOST_SHOT_DIR") ? getenv("HOST_SHOT_DIR") : ".", k++);
    FILE *f = fopen(p, "wb"); if (f) { fprintf(f, "P6\n%d %d\n255\n", FW, FH);
      for (int i = 0; i < FW * FH; i++) { uint8_t q[3] = { gs_fb[i] & 0xFF, (gs_fb[i] >> 8) & 0xFF, (gs_fb[i] >> 16) & 0xFF }; fwrite(q, 1, 3, f); } fclose(f); }
  }
}
/* `compact` (recorte + CLUT8 em gles_core.c) e uma OTIMIZACAO DE MEMORIA: liga so onde a RAM e curta (-DTCB_LOWMEM / -DTCB_COMPACT:
 * PS2, Dreamcast, 3DS, Vita) ou por TCB_COMPACT=1 / HOST_COMPACT=1 (testes). Nos PCs as texturas ficam em RGBA 8888, sem perda. */
/* quadro de video 480x272 ABGR: repete cada pixel k x k (k = escala de render) direto no framebuffer */
static void s_blit(const uint32_t *px, int w, int h) {
  if (!px || w != GS_BASE_W || h != GS_BASE_H) return;
  int k = gs_w / GS_BASE_W;
  if (k == 1) { memcpy(gs_fb, px, (size_t)GS_BASE_W * GS_BASE_H * 4); return; }
  for (int y = 0; y < gs_h; y++) {                      /* sem divisao por pixel: replica cada texel k vezes na linha */
    const uint32_t *src = px + (y / k) * GS_BASE_W; uint32_t *dst = gs_fb + (size_t)y * gs_w;
    for (int sx = 0; sx < GS_BASE_W; sx++) { uint32_t c = src[sx]; for (int j = 0; j < k; j++) *dst++ = c; }
  }
}
static GLBackend SW = { s_init, s_nop, s_nop, s_nop, s_clear, s_sc, s_bl, s_tc, s_td, s_tb, s_dr, false, s_blit };
const GLBackend *gles_backend_soft(void) {
#if defined(TCB_LOWMEM) || defined(TCB_COMPACT)
  SW.compact = true;
#else
  const char *e = getenv("TCB_COMPACT"); if (!e) e = getenv("HOST_COMPACT");
  SW.compact = e && e[0] == '1';
#endif
  return &SW;
}
#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif
static int g_scaleRequest;
void gles_soft_request_scale(int s) { g_scaleRequest = s < 1 ? 0 : s > 4 ? 4 : s; }
int gles_soft_scale_default(void) {
  if (g_scaleRequest > 0) return g_scaleRequest;
  const char *e = getenv("TCB_SCALE");
  if (e && *e) { int s = atoi(e); return s < 1 ? 1 : s > 4 ? 4 : s; }
#if defined(TCB_RENDER_SCALE)
  return TCB_RENDER_SCALE;
#elif defined(TCB_LOWMEM) || defined(TCB_SDL12) || defined(__EMSCRIPTEN__) || defined(__ANDROID__) || defined(__vita__) || defined(__SWITCH__) || \
      defined(__WIIU__) || defined(__3DS__) || defined(_3DS) || defined(_EE) || defined(__dreamcast__) || defined(__DREAMCAST__) || defined(_arch_dreamcast) || (defined(__APPLE__) && TARGET_OS_IPHONE)
  return 1;                      /* consoles e celulares: rasterizador por software, CPU curta */
#else
  return 2;                      /* PC (Windows/Linux/macOS): 960x544 */
#endif
}
void gles_soft_set_scale(int s) {
#if defined(TCB_NDS)
  (void)s; return;                                   /* tamanho fixo 256x144 */
#endif
  if (s < 1) s = 1; if (s > 4) s = 4;
  int w = GS_BASE_W * s, h = GS_BASE_H * s;
  if (w == gs_w && h == gs_h) return;
  uint32_t *nb = s == 1 ? gs_fb_static : (uint32_t *)calloc((size_t)w * h, sizeof(uint32_t));
  if (!nb) return;                                   /* sem memoria: fica no tamanho atual */
  if (gs_fb != gs_fb_static) free(gs_fb);
  gs_fb = nb; gs_w = w; gs_h = h; scx0 = 0; scy0 = 0; scx1 = w; scy1 = h;
}
void gles_soft_set_size(int w, int h) {
#if defined(TCB_NDS)
  (void)w; (void)h; return;
#endif
  if (w < GS_BASE_W) w = GS_BASE_W; if (h < GS_BASE_H) h = GS_BASE_H; if (w > 4096) w = 4096; if (h > 4096) h = 4096;
  if (w == gs_w && h == gs_h) return;
  uint32_t *nb = (w == GS_BASE_W && h == GS_BASE_H) ? gs_fb_static : (uint32_t *)calloc((size_t)w * h, sizeof(uint32_t));
  if (!nb) return;
  if (gs_fb != gs_fb_static) free(gs_fb);
  gs_fb = nb; gs_w = w; gs_h = h; scx0 = 0; scy0 = 0; scx1 = w; scy1 = h;
}
const uint32_t *gles_soft_framebuffer(void) { return gs_fb; }
#endif
