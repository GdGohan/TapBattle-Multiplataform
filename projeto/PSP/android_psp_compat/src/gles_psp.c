/* Backend GU (PSP) para gles_core.c. So compila com psp-gcc. */
#ifdef __PSP__
#include "gles_backend.h"
#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspgu.h>
#include <malloc.h>
#include <string.h>

#define BUF_W 512
#define SCR_W 480
#define SCR_H 272
static unsigned int __attribute__((aligned(16))) g_list[262144];
static unsigned int g_vramTop;
static void *vram_alloc(unsigned w, unsigned h, unsigned psm) {       /* offset em VRAM (o GU soma a base) */
  unsigned bpp = psm == GU_PSM_8888 ? 4 : 2, sz = w * h * bpp; void *r = (void *)(uintptr_t)g_vramTop; g_vramTop += sz; return r;
}
/* Texturas em 16 bits (RGBA4444): metade da RAM de RGBA8888. Com ~40 texturas 512x512 o jogo
 * passava de 40 MB so em texturas e a PSP ficava sem memoria (texturas brancas, .pac sem carregar).
 * Defina TEX_32BIT=1 para voltar a 8888. */
#ifndef TEX_32BIT
#define TEX_32BIT 0
#endif
typedef struct { void *data; int pw, ph, psm; bool swz, blank; uint16_t *clut; } PspTex;   /* blank: 100% transparente, sem RAM; draws sao pulados */
/* Cache de bind: evita reenviar TexMode/TexImage/filtro por draw quando a textura nao muda. */
static PspTex *g_curTex; static bool g_curLin, g_curRep, g_blankBound;
/* Endereco de um texel 16 bpp no layout swizzled do GE (bloco de 16 bytes x 8 linhas = 8x8 texels). */
static inline size_t swz16(int x, int y, int pw) { return (size_t)(((x >> 3) + (y >> 3) * (pw >> 3)) * 64 + (y & 7) * 8 + (x & 7)); }
/* Texel de 8 bpp no layout swizzled do GE (bloco de 16 bytes x 8 linhas). */
static inline size_t swz8(int x, int y, int pw) { return (size_t)(((x >> 4) + (y >> 3) * (pw >> 4)) * 128 + (y & 7) * 16 + (x & 15)); }
static unsigned g_stDraws, g_stTex, g_stBlank, g_stVerts, g_stFrames; static bool g_stBlendOn;   /* diagnostico: o que o jogo mandou desenhar */
static bool g_blend; static int g_scx, g_scy, g_scw = SCR_W, g_sch = SCR_H; static bool g_sc;

static bool b_init(int w, int h) {
  (void)w; (void)h; g_vramTop = 0;
  void *fb0 = vram_alloc(BUF_W, SCR_H, GU_PSM_8888), *fb1 = vram_alloc(BUF_W, SCR_H, GU_PSM_8888), *zb = vram_alloc(BUF_W, SCR_H, GU_PSM_4444);
  sceGuInit(); sceGuStart(GU_DIRECT, g_list);
  sceGuDrawBuffer(GU_PSM_8888, fb0, BUF_W); sceGuDispBuffer(SCR_W, SCR_H, fb1, BUF_W); sceGuDepthBuffer(zb, BUF_W);
  sceGuOffset(2048 - SCR_W / 2, 2048 - SCR_H / 2); sceGuViewport(2048, 2048, SCR_W, SCR_H);
  sceGuDepthRange(65535, 0); sceGuScissor(0, 0, SCR_W, SCR_H); sceGuEnable(GU_SCISSOR_TEST);
  sceGuDisable(GU_DEPTH_TEST); sceGuDisable(GU_CULL_FACE); sceGuShadeModel(GU_SMOOTH);
  sceGuTexFunc(GU_TFX_MODULATE, GU_TCC_RGBA); sceGuTexScale(1.f, 1.f); sceGuTexOffset(0.f, 0.f);
  sceGuFinish(); sceGuSync(0, 0); sceDisplayWaitVblankStart(); sceGuDisplay(GU_TRUE); return true;
}
static void b_shutdown(void) { sceGuTerm(); }
static void b_begin(void) { sceGuStart(GU_DIRECT, g_list); g_curTex = NULL; g_blankBound = false; }
/* Sobreposicao desenhada por cima do jogo, na mesma lista do GU (video do Video.dac com mascara). */
static void (*g_overlay)(void);
void gles_psp_set_overlay(void (*fn)(void)) { g_overlay = fn; }
static void b_end(void) {
  if (++g_stFrames % 120 == 0) { Log_if("GU", "quadro %u: draws=%u texturizados=%u pulados(blank)=%u vertices=%u blend=%d", g_stFrames, g_stDraws, g_stTex, g_stBlank, g_stVerts, g_stBlendOn); }
  g_stDraws = g_stTex = g_stBlank = g_stVerts = 0;
  if (g_overlay) { sceGuDisable(GU_SCISSOR_TEST); sceGuEnable(GU_TEXTURE_2D); sceGuTexFunc(GU_TFX_REPLACE, GU_TCC_RGB); g_overlay(); g_curTex = NULL; }
  sceGuFinish(); sceGuSync(0, 0); sceDisplayWaitVblankStart(); sceGuSwapBuffers();
}
static void b_clear(uint32_t abgr, bool color, bool depth) {
  sceGuClearColor(abgr); int f = 0; if (color) f |= GU_COLOR_BUFFER_BIT; if (depth) f |= GU_DEPTH_BUFFER_BIT; sceGuClear(f);
}
static void b_scissor(bool en, int x, int y, int w, int h) {
  g_sc = en; g_scx = x; g_scy = y; g_scw = w; g_sch = h;
  if (en) sceGuScissor(x < 0 ? 0 : x, y < 0 ? 0 : y, x + w, y + h); else sceGuScissor(0, 0, SCR_W, SCR_H);
}
static void blend_src(GLenum f, int *op, unsigned *fix) {
  *fix = 0;
  switch (f) {
    case GL_SRC_ALPHA: *op = GU_SRC_ALPHA; break; case GL_ONE_MINUS_SRC_ALPHA: *op = GU_ONE_MINUS_SRC_ALPHA; break;
    case GL_DST_ALPHA: *op = GU_DST_ALPHA; break; case GL_DST_COLOR: *op = GU_DST_COLOR; break;
    case GL_ONE: *op = GU_FIX; *fix = 0xFFFFFF; break; default: *op = GU_FIX; *fix = 0; break;
  }
}
static void blend_dst(GLenum f, int *op, unsigned *fix) {
  *fix = 0;
  switch (f) {
    case GL_SRC_ALPHA: *op = GU_SRC_ALPHA; break; case GL_ONE_MINUS_SRC_ALPHA: *op = GU_ONE_MINUS_SRC_ALPHA; break;
    case GL_DST_ALPHA: *op = GU_DST_ALPHA; break; case GL_SRC_COLOR: *op = GU_SRC_COLOR; break; case GL_ONE_MINUS_SRC_COLOR: *op = GU_ONE_MINUS_SRC_COLOR; break;
    case GL_ONE: *op = GU_FIX; *fix = 0xFFFFFF; break; default: *op = GU_FIX; *fix = 0; break;
  }
}
static void b_blend(bool en, GLenum s, GLenum d) {
  g_stBlendOn = en; g_blend = en; if (!en) { sceGuDisable(GU_BLEND); return; }
  int so, dop; unsigned sf, df; blend_src(s, &so, &sf); blend_dst(d, &dop, &df);
  sceGuEnable(GU_BLEND); sceGuBlendFunc(GU_ADD, so, dop, sf, df);
}
static void *b_tex_create(const GLTexImage *img) {
  PspTex *t = malloc(sizeof *t); if (!t) return NULL;
  memset(t, 0, sizeof *t);
  size_t n = (size_t)img->pw * img->ph;
  t->pw = img->pw; t->ph = img->ph;
  if (img->idx) {                                      /* compactada: CLUT8 (1 byte/pixel) + paleta RGBA4444 */
    uint8_t *d = memalign(16, n); uint16_t *cl = memalign(16, 256 * 2);
    if (!d || !cl) { free(d); free(cl); free(t); Log_wf("GU", "sem memoria para textura CLUT8 %dx%d", img->pw, img->ph); return NULL; }
    t->swz = (img->pw >= 16 && (img->ph & 7) == 0);
    if (t->swz) { for (int y = 0; y < img->ph; y++) for (int x = 0; x < img->pw; x++) d[swz8(x, y, img->pw)] = img->idx[(size_t)y * img->pw + x]; }
    else memcpy(d, img->idx, n);
    memset(cl, 0, 256 * 2);
    for (int i = 0; i < img->nclut && i < 256; i++) { uint32_t c = img->clut[i]; cl[i] = (uint16_t)(((c >> 4) & 0x000F) | ((c >> 8) & 0x00F0) | ((c >> 12) & 0x0F00) | ((c >> 16) & 0xF000)); }
    t->data = d; t->clut = cl; t->psm = GU_PSM_T8;
    sceKernelDcacheWritebackRange(d, n); sceKernelDcacheWritebackRange(cl, 256 * 2); return t;
  }
  const uint32_t *src = img->data;
  {                                                    /* 100% transparente: nao ocupa RAM (blend com alfa 0 nao muda o quadro) */
    size_t k = 0; while (k < n && (src[k] >> 24) == 0) k++;
    if (k == n) { t->blank = true; t->psm = GU_PSM_4444; return t; }
  }
#if TEX_32BIT
  size_t sz = n * 4;
  t->data = memalign(16, sz); if (!t->data) { free(t); Log_wf("GU", "sem memoria para textura %dx%d", img->pw, img->ph); return NULL; }
  memcpy(t->data, img->data, sz); t->psm = GU_PSM_8888;
#else
  size_t sz = n * 2;
  uint16_t *d = memalign(16, sz); if (!d) { free(t); Log_wf("GU", "sem memoria para textura %dx%d", img->pw, img->ph); return NULL; }
  /* swizzle so quando largura >= 8 e altura multipla de 8 (texturas menores, ex.: 1x1, ficam lineares) */
  t->swz = (img->pw >= 8 && (img->pw & 7) == 0 && (img->ph & 7) == 0);
  for (int y = 0; y < img->ph; y++) for (int x = 0; x < img->pw; x++) {
    uint32_t c = src[(size_t)y * img->pw + x];          /* ABGR8888 -> ABGR4444 (formato GU_PSM_4444) */
    d[t->swz ? swz16(x, y, img->pw) : (size_t)y * img->pw + x] =
      (uint16_t)(((c >> 4) & 0x000F) | ((c >> 8) & 0x00F0) | ((c >> 12) & 0x0F00) | ((c >> 16) & 0xF000));
  }
  t->data = d; t->psm = GU_PSM_4444;
#endif
  sceKernelDcacheWritebackRange(t->data, sz); return t;
}
static void b_tex_destroy(void *h) { PspTex *t = h; if (t) { if (g_curTex == t) g_curTex = NULL; free(t->data); free(t->clut); free(t); } }
/* PSP GU usa UV em texels (nao normalizado). A camada GLES envia UV normalizado para o
 * tamanho pw x ph da textura ligada; g_tw/g_th convertem na hora do desenho. */
static float g_tw = 1.f, g_th = 1.f;
static void b_tex_bind(void *h, bool linear, bool repeat) {
  PspTex *t = h; if (!t) { sceGuDisable(GU_TEXTURE_2D); g_curTex = NULL; g_blankBound = false; return; }
  if (t->blank) { g_blankBound = true; g_curTex = NULL; return; }     /* draw pulado em b_draw */
  g_blankBound = false;
  g_tw = (float)t->pw; g_th = (float)t->ph;
  if (t == g_curTex && linear == g_curLin && repeat == g_curRep) return;   /* nada mudou */
  sceGuEnable(GU_TEXTURE_2D);
  if (t->clut) { sceGuClutMode(GU_PSM_4444, 0, 0xFF, 0); sceGuClutLoad(256 / 8, t->clut); }
  sceGuTexMode(t->psm, 0, 0, t->swz ? 1 : 0); sceGuTexImage(0, t->pw, t->ph, t->pw, t->data);
  sceGuTexFilter(linear ? GU_LINEAR : GU_NEAREST, linear ? GU_LINEAR : GU_NEAREST); sceGuTexWrap(repeat ? GU_REPEAT : GU_CLAMP, repeat ? GU_REPEAT : GU_CLAMP);
  sceGuTexSync(); g_curTex = t; g_curLin = linear; g_curRep = repeat;
}
static int prim(GLenum m) {
  switch (m) { case GL_POINTS: return GU_POINTS; case GL_LINES: return GU_LINES; case GL_LINE_STRIP: return GU_LINE_STRIP;
               case GL_TRIANGLE_STRIP: return GU_TRIANGLE_STRIP; case GL_TRIANGLE_FAN: return GU_TRIANGLE_FAN; default: return GU_TRIANGLES; }
}
static void b_draw(GLenum mode, const GLVertex *v, int n, bool textured) {
  g_stDraws++; g_stVerts += (unsigned)n; if (textured) g_stTex++; if (textured && g_blankBound) g_stBlank++;
  if (textured && g_blankBound) return;                 /* textura 100% transparente: nada a desenhar */
  if (!textured) { sceGuDisable(GU_TEXTURE_2D); g_curTex = NULL; }
  GLVertex *mem = sceGuGetMemory((int)(sizeof(GLVertex) * n));
  if (textured) { const float tw = g_tw, th = g_th; for (int i = 0; i < n; i++) { mem[i] = v[i]; mem[i].u *= tw; mem[i].v *= th; } }   /* UV normalizado -> texels (modo "through" do GU nao usa TexScale); uma passada so */
  else memcpy(mem, v, sizeof(GLVertex) * n);
  sceGuDrawArray(prim(mode), GU_TEXTURE_32BITF | GU_COLOR_8888 | GU_VERTEX_32BITF | GU_TRANSFORM_2D, n, 0, mem);
}
/* Um quadro em que o utilitario do sistema (OSK) desenha por cima: begin/clear/finish/sync -> fn() -> vblank/swap. */
void gles_psp_frame_with_overlay(void (*fn)(void)) {
  sceGuStart(GU_DIRECT, g_list); sceGuClearColor(0xFF000000); sceGuClear(GU_COLOR_BUFFER_BIT | GU_DEPTH_BUFFER_BIT); sceGuFinish(); sceGuSync(0, 0);
  if (fn) fn(); sceDisplayWaitVblankStart(); sceGuSwapBuffers();
}
static const GLBackend B = { b_init, b_shutdown, b_begin, b_end, b_clear, b_scissor, b_blend, b_tex_create, b_tex_destroy, b_tex_bind, b_draw, true };
const GLBackend *gles_backend_gu(void) { return &B; }
#else
#include "gles_backend.h"
const GLBackend *gles_backend_gu(void) { return NULL; }     /* host: use g_gl_backend = gles_backend_record() */
#endif
