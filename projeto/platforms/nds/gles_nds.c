/* Backend GPU do Nintendo DS (motor 3D do ARM9 via libnds) para gles_core.c.
 *
 * O jogo entrega triangulos em coordenadas de tela do quadro 480x272 (origem no topo-esquerdo), como no PSP/3DS.
 * Aqui cada triangulo vira vertices do videoGL; o nds_hw.c junta tudo em lotes e manda para o motor.
 * O DS nao tem alfa por vertice: a transparencia de cada poligono vem de POLY_ALPHA (0..31), tirada do alfa do
 * primeiro vertice (o jogo pinta sprites inteiros com o mesmo alfa; as partes transparentes sao textura).
 *
 * Texturas (compact = true, igual ao PSP/3DS): o gles_core recorta e quantiza para 8 bits (indices + paleta).
 * No DS isso cai direto no formato nativo GL_RGB256 (paleta 15 bits + bit de transparencia por cor), que gasta
 * 1 byte por texel em vez de 4. Sem paleta, vai GL_RGBA (15 bits + 1 bit de alfa). Tamanho sempre potencia de 2
 * (8..1024), porque o motor exige. So nds_hw.c ve o <nds.h>. */
#include "gles_backend.h"
#include "nds_hw.h"
#include <stdlib.h>
#include <string.h>

#define GAME_W 480
#define GAME_H 272
#ifndef TCB_NDS_VRAM_KB
#define TCB_NDS_VRAM_KB 352                       /* VRAM de textura reservada para o jogo (bancos B/C/D = 384 KB) */
#endif

typedef struct NdsTex {
  int id;                                         /* nome no videoGL (0 = falhou) */
  int w, h;                                       /* tamanho real da imagem (para as coords de textura) */
  int bytes;                                      /* VRAM ocupada */
  struct NdsTex *next;
} NdsTex;

static NdsTex *g_texs;
static NdsTex *g_bound;                             /* textura ligada por ultimo (o gles_core liga antes de desenhar) */
static int g_vram;                                /* soma dos bytes em VRAM */
static unsigned g_texFail, g_vramPeak;

static int pow2(int v) { int p = 8; while (p < v) p <<= 1; return p; }
static inline int abgr15(uint32_t c) { return (int)(((c & 0xF8u) >> 3) | ((c & 0xF800u) >> 6) | ((c & 0xF80000u) >> 9)); }

static bool b_init(int w, int h) {
  (void)w; (void)h;
  nds_hw_video_init();
  return true;
}
static void b_shutdown(void) { }
static void b_begin(void) { nds_hw_begin(); }
static void b_end(void) { nds_hw_end(); }
static void b_clear(uint32_t abgr, bool color, bool depth) {
  (void)depth;
  if (!color) return;
  nds_hw_clear(abgr15(abgr), (int)((abgr >> 27) & 0x1F));
}
static void b_scissor(bool en, int x, int y, int w, int h) { nds_hw_view(en ? x : 0, en ? y : 0, en ? w : 0, en ? h : 0); }
static void b_blend(bool en, GLenum s, GLenum d) { (void)s; (void)d; nds_hw_blend(en); }   /* o DS so faz src*a + dst*(1-a) */

/* ---------- texturas ---------- */
static void *b_tex_create(const GLTexImage *img) {
  if (!img || (!img->data && !(img->idx && img->clut))) return NULL;
  int pw = pow2(img->pw), ph = pow2(img->ph);
  if (pw > 1024 || ph > 1024) { g_texFail++; return NULL; }
  bool pal = img->idx && img->clut;
  int bytes = pw * ph * (pal ? 1 : 2) + (pal ? 512 : 0);
  if (g_vram + bytes > TCB_NDS_VRAM_KB * 1024) {       /* sem VRAM: o gles_core desenha a cor sem textura */
    g_texFail++;
    return NULL;
  }
  NdsTex *t = (NdsTex *)calloc(1, sizeof *t);
  if (!t) return NULL;
  if (pal) {
    uint8_t *idx = (uint8_t *)calloc(1, (size_t)pw * ph);          /* o resto do pow2 fica no indice 0 (transparente) */
    unsigned short clut[256];
    if (!idx) { free(t); return NULL; }
    int n = img->nclut > 256 ? 256 : img->nclut;
    for (int i = 0; i < 256; i++) {
      uint32_t c = i < n ? img->clut[i] : 0u;                      /* ABGR8888, entrada 0 = transparente */
      int a = (int)((c >> 27) & 0x1F);
      clut[i] = (unsigned short)(((a ? 1 : 0) << 15) | abgr15(c));  /* A1B5G5R5: bit 15 = opaco */
    }
    for (int y = 0; y < img->ph; y++) memcpy(idx + (size_t)y * pw, img->idx + (size_t)y * img->pw, (size_t)img->pw);
    t->id = nds_hw_tex_new(pw, ph, 1, idx, clut, NULL);
    free(idx);
  } else {
    unsigned short *px = (unsigned short *)malloc((size_t)pw * ph * 2);
    if (!px) { free(t); return NULL; }
    memset(px, 0, (size_t)pw * ph * 2);
    for (int y = 0; y < img->ph; y++) for (int x = 0; x < img->pw; x++) {
      uint32_t c = img->data[(size_t)y * img->pw + x];
      px[(size_t)y * pw + x] = (unsigned short)(((c >> 27) ? 0x8000 : 0) | abgr15(c));   /* bit 15 = alfa (1 bit) */
    }
    t->id = nds_hw_tex_new(pw, ph, 0, NULL, NULL, px);
    free(px);
  }
  if (!t->id) { g_texFail++; free(t); return NULL; }
  t->w = img->w; t->h = img->h; t->bytes = bytes;
  t->next = g_texs; g_texs = t;
  g_vram += bytes; if ((unsigned)g_vram > g_vramPeak) g_vramPeak = (unsigned)g_vram;
  return t;
}

static void b_tex_destroy(void *h) {
  NdsTex *t = (NdsTex *)h;
  if (!t) return;
  if (g_bound == t) g_bound = NULL;
  for (NdsTex **pp = &g_texs; *pp; pp = &(*pp)->next) if (*pp == t) { *pp = t->next; break; }
  g_vram -= t->bytes;
  nds_hw_tex_free(t->id);
  free(t);
}

static void b_tex_bind(void *h, bool linear, bool repeat) {
  g_bound = (NdsTex *)h;
  if (g_bound) nds_hw_tex_bind(g_bound->id, linear ? 1 : 0, repeat ? 1 : 0);
}

/* ---------- desenho ---------- */
static NdsTex *g_cur;

static void tri(const GLVertex *a, const GLVertex *b, const GLVertex *c) {
  int v[21];
  const GLVertex *in[3] = { a, b, c };
  float sw = g_cur ? (float)g_cur->w * 16.f : 0.f, sh = g_cur ? (float)g_cur->h * 16.f : 0.f;
  for (int i = 0; i < 3; i++) {
    const GLVertex *p = in[i];
    int *o = v + i * 7;
    o[0] = (int)(p->x + (p->x < 0.f ? -0.5f : 0.5f));
    o[1] = (int)(p->y + (p->y < 0.f ? -0.5f : 0.5f));
    o[2] = (int)(p->u * sw + 0.5f);
    o[3] = (int)(p->v * sh + 0.5f);                     /* no DS a 1a linha da textura e t = 0 (sem a inversao do 3DS) */
    o[4] = (int)(p->color & 0xFF);
    o[5] = (int)((p->color >> 8) & 0xFF);
    o[6] = (int)((p->color >> 16) & 0xFF);
  }
  int alpha = (int)(((a->color >> 24) & 0xFF) * 31u / 255u);
  nds_hw_tri(v, 3, alpha, g_cur != NULL);
}

static void b_draw(GLenum mode, const GLVertex *v, int n, bool textured) {
  if (!v || n < 3) return;
  g_cur = textured ? g_bound : NULL;
  if (textured && !g_cur) return;                     /* textura nao criada (sem VRAM): nao desenha em vez de pintar um retangulo */
  switch (mode) {
    case GL_TRIANGLES: for (int i = 0; i + 2 < n; i += 3) tri(&v[i], &v[i + 1], &v[i + 2]); break;
    case GL_TRIANGLE_STRIP: for (int i = 0; i + 2 < n; i++) tri(&v[i], &v[i + 1 + (i & 1)], &v[i + 2 - (i & 1)]); break;
    case GL_TRIANGLE_FAN: for (int i = 1; i + 1 < n; i++) tri(&v[0], &v[i], &v[i + 1]); break;
    default: break;
  }
}

static const GLBackend B = { b_init, b_shutdown, b_begin, b_end, b_clear, b_scissor, b_blend, b_tex_create, b_tex_destroy, b_tex_bind, b_draw, true, NULL };
const GLBackend *gles_backend_nds(void) { return &B; }
