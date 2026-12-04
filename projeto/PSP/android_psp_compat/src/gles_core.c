/* GLES20/GL10 -> backend (GU). Emula os shaders conhecidos do jogo (ver android_gles.h). */
#include "ap_prof.h"
#include "gles_backend.h"
<<<<<<< HEAD
=======
#include "gles_stereo.h"
>>>>>>> deec5fe (commit)
#include "gles_tiles.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "stb_image.h"          /* so stbi_zlib_decode_malloc (a implementacao esta em stb_impl.c) */

const GLBackend *g_gl_backend;
static int g_fbW, g_fbH;

/* ---------- texturas ---------- */
static int pow2(int v) { int p = 1; while (p < v) p <<= 1; return p; }
bool GLTex_prepare(GLTexImage *o, const void *pixels, int w, int h, GLenum fmt) {
  memset(o, 0, sizeof *o); if (w <= 0 || h <= 0) return false;
  int bpp = fmt == GL_RGBA ? 4 : fmt == GL_RGB ? 3 : fmt == GL_ALPHA ? 1 : 0; if (!bpp) return false;
  int sw = w, sh = h, step = 1;
  while (sw / step > 512 || sh / step > 512) step *= 2;                  /* limite do GU: 512x512 */
  int tw = (sw + step - 1) / step, th = (sh + step - 1) / step, pw = pow2(tw), ph = pow2(th);
  if (pw < 8) pw = 8; if (ph < 8) ph = 8;                                  /* tamanho minimo seguro */
  uint32_t *d = calloc((size_t)pw * ph, 4); if (!d) return false;
  if (pixels) for (int y = 0; y < th; y++) for (int x = 0; x < tw; x++) {
    const uint8_t *p = (const uint8_t *)pixels + ((size_t)(y * step) * w + x * step) * bpp; uint8_t r, g, b, a;
    if (bpp == 4) { r = p[0]; g = p[1]; b = p[2]; a = p[3]; } else if (bpp == 3) { r = p[0]; g = p[1]; b = p[2]; a = 255; } else { r = g = b = 255; a = p[0]; }
    d[(size_t)y * pw + x] = (uint32_t)a << 24 | (uint32_t)b << 16 | (uint32_t)g << 8 | r;      /* GU_PSM_8888 = ABGR */
  }
  o->data = d; o->w = tw; o->h = th; o->pw = pw; o->ph = ph; return true;
}
void GLTex_free(GLTexImage *t) { free(t->data); free(t->idx); free(t->clut); memset(t, 0, sizeof *t); }

/* ---------- compactacao de texturas: recorte + paleta de 8 bits ----------
 * O jogo carrega personagens com centenas de PNGs (char01 = 233 imagens, ~95 MB em RGBA4444 no PSP, que tem ~40 MB uteis):
 * o malloc falhava e o PSP dava "Invalid Memory Access" ao comecar a batalha. Duas reducoes sem mudar o jogo:
 *   1. Recorte: guarda so a caixa dos pixels com alfa > 0 (+1 px de margem). O UV do jogo e relativo a imagem inteira; submit()
 *      corrige com escala+deslocamento (Tex.su/sv/ou/ov), entao nada muda para quem desenha.
 *   2. CLUT8: imagens grandes com transparencia (sprites) viram 1 byte/pixel + paleta (median-cut sobre RGBA4444), a metade do
 *      RGBA4444. Imagens opacas (fundos, arte do titulo) ficam em 4444 sem perda, enquanto couber no orcamento.
 * So roda se o backend declarar `compact` (PSP e o host de teste). */
static int pow2_min8(int v) { int p = 8; while (p < v) p <<= 1; return p; }
#ifdef TCB_LOWMEM
#define TEX_LOSSLESS_BUDGET 0u                       /* baixo consumo (PS2/Dreamcast): todo sprite/fundo grande vai para CLUT8 */
#define TEX_CLUT_MIN_PIXELS (32 * 32)
#else
#define TEX_LOSSLESS_BUDGET (14u * 1024u * 1024u)   /* ate aqui, texturas opacas ficam em 4444; alem, tudo grande vira CLUT8 */
#define TEX_CLUT_MIN_PIXELS (128 * 128)
#endif
static size_t g_texBytes;                           /* estimativa do que as texturas ocupam no backend */
static size_t g_tileBytes;                          /* texturas > 512 px (em tiles RGBA, sem compactacao) */
size_t ap_tex_bytes(void) { return g_texBytes; }
size_t ap_tile_bytes(void) { return g_tileBytes; }

typedef struct { uint16_t key; uint32_t cnt; } QCol;
static int g_qch;
static int q_cmp(const void *a, const void *b) {
  return (int)(((const QCol *)a)->key >> (g_qch * 4) & 15) - (int)(((const QCol *)b)->key >> (g_qch * 4) & 15);
}
static inline uint16_t q_key(uint32_t c) {      /* ABGR8888 -> chave 4444: a<<12 | b<<8 | g<<4 | r */
  return (uint16_t)(((c >> 28) << 12) | (((c >> 20) & 15) << 8) | (((c >> 12) & 15) << 4) | ((c >> 4) & 15));
}
/* Quantiza px (pw*ph ABGR8888, ja com alfa pre-multiplicado) para ate 256 cores. clut[0] e sempre o transparente exato.
 * Devolve false (sem alocar nada) se faltar memoria. */
static bool quantize_t8(const uint32_t *px, int pw, int ph, uint8_t **outIdx, uint32_t **outClut, int *outN) {
  size_t n = (size_t)pw * ph;
  uint32_t *hist = calloc(65536, sizeof *hist); uint8_t *lut = malloc(65536); uint8_t *idx = malloc(n);
  QCol *cols = malloc(65536 * sizeof *cols); uint32_t *clut = calloc(256, sizeof *clut);
  if (!hist || !lut || !idx || !cols || !clut) { free(hist); free(lut); free(idx); free(cols); free(clut); return false; }
  for (size_t i = 0; i < n; i++) { uint16_t k = q_key(px[i]); if (k >> 12) hist[k]++; }
  int nc = 0; for (int k = 1; k < 65536; k++) if (hist[k]) { cols[nc].key = (uint16_t)k; cols[nc].cnt = hist[k]; nc++; }
  memset(lut, 0, 65536);
  int np = 1;                                      /* entrada 0 = transparente */
  if (nc <= 255) {
    for (int i = 0; i < nc; i++) lut[cols[i].key] = (uint8_t)np++, clut[np - 1] = 0;   /* paleta preenchida abaixo */
    for (int i = 0; i < nc; i++) {
      unsigned k = cols[i].key, r = k & 15, g = (k >> 4) & 15, b = (k >> 8) & 15, a = (k >> 12) & 15;
      clut[lut[k]] = a * 17u << 24 | b * 17u << 16 | g * 17u << 8 | r * 17u;
    }
  } else {
    int lo[256], hi[256], nb = 1; lo[0] = 0; hi[0] = nc;
    while (nb < 255) {
      int best = -1, bscore = 0, bch = 0;           /* caixa de maior amplitude (desempate: mais pixels) */
      for (int b = 0; b < nb; b++) {
        if (hi[b] - lo[b] < 2) continue;
        int mn[4] = {15, 15, 15, 15}, mx[4] = {0, 0, 0, 0};
        for (int i = lo[b]; i < hi[b]; i++) for (int c = 0; c < 4; c++) { int v = (cols[i].key >> (c * 4)) & 15; if (v < mn[c]) mn[c] = v; if (v > mx[c]) mx[c] = v; }
        for (int c = 0; c < 4; c++) { int sc = (mx[c] - mn[c]) * 1024 + ((hi[b] - lo[b]) > 1023 ? 1023 : (hi[b] - lo[b])); if (sc > bscore) { bscore = sc; best = b; bch = c; } }
      }
      if (best < 0) break;
      g_qch = bch; qsort(cols + lo[best], (size_t)(hi[best] - lo[best]), sizeof *cols, q_cmp);
      uint64_t tot = 0; for (int i = lo[best]; i < hi[best]; i++) tot += cols[i].cnt;
      uint64_t acc = 0; int cut = lo[best] + 1;
      for (int i = lo[best]; i < hi[best] - 1; i++) { acc += cols[i].cnt; cut = i + 1; if (acc * 2 >= tot) break; }
      lo[nb] = cut; hi[nb] = hi[best]; hi[best] = cut; nb++;
    }
    for (int b = 0; b < nb; b++) {
      uint64_t s[4] = {0, 0, 0, 0}, tot = 0;
      for (int i = lo[b]; i < hi[b]; i++) { tot += cols[i].cnt; for (int c = 0; c < 4; c++) s[c] += (uint64_t)((cols[i].key >> (c * 4)) & 15) * cols[i].cnt; }
      unsigned v[4]; for (int c = 0; c < 4; c++) v[c] = (unsigned)((s[c] + tot / 2) / tot);
      if (v[3] == 0) v[3] = 1;                      /* so o indice 0 e totalmente transparente */
      clut[np] = v[3] * 17u << 24 | v[2] * 17u << 16 | v[1] * 17u << 8 | v[0] * 17u;
      for (int i = lo[b]; i < hi[b]; i++) lut[cols[i].key] = (uint8_t)np;
      np++;
    }
  }
  for (size_t i = 0; i < n; i++) { uint16_t k = q_key(px[i]); idx[i] = (k >> 12) ? lut[k] : 0; }
  free(hist); free(lut); free(cols);
  *outIdx = idx; *outClut = clut; *outN = np; return true;
}

/* Recorta/quantiza `img` (ABGR8888 pw*ph, w*h uteis; assume a posse de img->data). Preenche o mapa de UV do Tex.
 * Sem efeito (devolve false) se nao compensar; nesse caso img fica como estava. */
typedef struct { float su, sv, ou, ov; } UVMap;
static bool tex_compact(GLTexImage *img, UVMap *uv, size_t *bytes) {
  const int w = img->w, h = img->h;
  uv->su = (float)w / img->pw; uv->sv = (float)h / img->ph; uv->ou = uv->ov = 0.f;
  *bytes = (size_t)img->pw * img->ph * 2;
  if (!g_gl_backend || !g_gl_backend->compact || !img->data || w <= 0 || h <= 0) return false;
  int x0 = w, y0 = h, x1 = -1, y1 = -1; size_t clear = 0;
  for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) {
    if (img->data[(size_t)y * img->pw + x] >> 24) { if (x < x0) x0 = x; if (x > x1) x1 = x; if (y < y0) y0 = y; if (y > y1) y1 = y; }
    else clear++;
  }
  if (x1 < 0) return false;                         /* 100% transparente: o backend ja trata */
  if (x0 > 0) x0--; if (y0 > 0) y0--; if (x1 < w - 1) x1++; if (y1 < h - 1) y1++;     /* 1 px de margem transparente (filtro/clamp) */
  int cw = x1 - x0 + 1, ch = y1 - y0 + 1, pw = pow2_min8(cw), ph = pow2_min8(ch);
  bool crop = (size_t)pw * ph < (size_t)img->pw * img->ph;
  if (!crop) { pw = img->pw; ph = img->ph; x0 = y0 = 0; cw = w; ch = h; }
  size_t npx = (size_t)pw * ph;
  bool transparent = clear * 10 >= (size_t)w * h;   /* >=10% de pixels transparentes: sprite */
  bool want8 = npx >= TEX_CLUT_MIN_PIXELS && (transparent || g_texBytes >= TEX_LOSSLESS_BUDGET);
  if (!crop && !want8) return false;
  uint32_t *cd = img->data;
  if (crop) {
    cd = calloc(npx, sizeof *cd); if (!cd) return false;
    for (int y = 0; y < ch; y++) memcpy(cd + (size_t)y * pw, img->data + (size_t)(y0 + y) * img->pw + x0, (size_t)cw * sizeof *cd);
  }
  uint8_t *idx = NULL; uint32_t *clut = NULL; int nclut = 0;
  if (want8 && quantize_t8(cd, pw, ph, &idx, &clut, &nclut)) {
    if (crop) free(cd);
    free(img->data); img->data = NULL; img->idx = idx; img->clut = clut; img->nclut = nclut;
    *bytes = npx + 512;
  } else if (crop) {
    free(img->data); img->data = cd; *bytes = npx * 2;
  } else return false;
  uv->su = (float)w / pw; uv->sv = (float)h / ph; uv->ou = -(float)x0 / pw; uv->ov = -(float)y0 / ph;
  img->w = cw; img->h = ch; img->pw = pw; img->ph = ph;
  return true;
}

/* ---------- cache de texturas (consoles com pouca RAM) ----------
 * Na luta o jogo mantem ~90 paginas de sprite 512x512 vivas (os dois lutadores inteiros), mas cada quadro usa poucas.
 * Com o cache ligado, cada textura CLUT8 grande guarda so os indices comprimidos (LZ, 5-15x menor em sprites) + a paleta;
 * o handle do backend (copia descomprimida) existe so para as usadas recentemente, ate o orcamento TCB_TEXCACHE_KB.
 * Uma textura so e descarregada se nao foi usada nos 2 ultimos quadros: PSP (GE) e 3DS (citro3d) ainda podem estar desenhando o
 * quadro anterior a partir da lista de comandos. Orcamento: TCB_TEXCACHE_KB (variavel de ambiente ou -D na compilacao). */
#ifndef TCB_TEXCACHE_KB
#if defined(TCB_LOWMEM)
#define TCB_TEXCACHE_KB 4096                             /* PS2 / Dreamcast: 32 MB / 16 MB de RAM */
#elif defined(__PSP__) || defined(__3DS__) || defined(_3DS)
#define TCB_TEXCACHE_KB 8192                             /* PSP-1000 tem ~24 MB livres; 3DS antigo ~64 MB para tudo */
#else
#define TCB_TEXCACHE_KB 0                                /* 0 = desligado (PC, Vita, Switch, Wii U, celulares) */
#endif
#endif
static long g_cacheBudget = -1; static size_t g_cacheBytes, g_cacheZBytes; static uint32_t g_frameNo; size_t ap_texcache_loads;
static bool cache_on(void) {
  if (g_cacheBudget < 0) { const char *e = getenv("TCB_TEXCACHE_KB"); g_cacheBudget = (e && *e ? atol(e) : TCB_TEXCACHE_KB) * 1024L; }
  return g_cacheBudget > 0;
}
void ap_texcache_stats(size_t *resident, size_t *compressed) { *resident = g_cacheBytes; *compressed = g_cacheZBytes; }

/* LZ simples (formato de blocos do LZ4): token = literais(4 bits) | (casamento-4)(4 bits), extensoes de 255, offset de 16 bits. */
static uint8_t *lz_pack(const uint8_t *src, uint32_t n, uint32_t *outLen) {
  uint32_t cap = n + n / 255 + 16; uint8_t *dst = (uint8_t *)malloc(cap); uint32_t *ht = (uint32_t *)malloc(4096 * sizeof *ht);
  if (!dst || !ht) { free(dst); free(ht); return NULL; }
  memset(ht, 0xFF, 4096 * sizeof *ht);
  uint32_t ip = 0, anchor = 0, op = 0;
  #define LZ_RD32(p) ((uint32_t)(p)[0] | (uint32_t)(p)[1] << 8 | (uint32_t)(p)[2] << 16 | (uint32_t)(p)[3] << 24)
  while (n >= 13 && ip + 12 <= n) {
    uint32_t seq = LZ_RD32(src + ip), h = (seq * 2654435761u) >> 20, ref = ht[h]; ht[h] = ip;
    if (ref == 0xFFFFFFFFu || ip - ref > 65535 || LZ_RD32(src + ref) != seq) { ip++; continue; }
    uint32_t ml = 4; while (ip + ml < n - 5 && src[ref + ml] == src[ip + ml]) ml++;
    uint32_t lit = ip - anchor, mlx = ml - 4;
    uint8_t *tok = dst + op++;
    *tok = (uint8_t)((lit >= 15 ? 15 : lit) << 4 | (mlx >= 15 ? 15 : mlx));
    if (lit >= 15) { uint32_t r = lit - 15; while (r >= 255) { dst[op++] = 255; r -= 255; } dst[op++] = (uint8_t)r; }
    memcpy(dst + op, src + anchor, lit); op += lit;
    uint32_t off = ip - ref; dst[op++] = (uint8_t)off; dst[op++] = (uint8_t)(off >> 8);
    if (mlx >= 15) { uint32_t r = mlx - 15; while (r >= 255) { dst[op++] = 255; r -= 255; } dst[op++] = (uint8_t)r; }
    ip += ml; anchor = ip;
  }
  #undef LZ_RD32
  uint32_t lit = n - anchor;
  dst[op++] = (uint8_t)((lit >= 15 ? 15 : lit) << 4);
  if (lit >= 15) { uint32_t r = lit - 15; while (r >= 255) { dst[op++] = 255; r -= 255; } dst[op++] = (uint8_t)r; }
  memcpy(dst + op, src + anchor, lit); op += lit;
  free(ht);
  uint8_t *fit = (uint8_t *)realloc(dst, op); if (fit) dst = fit;
  *outLen = op; return dst;
}
static bool lz_unpack(const uint8_t *src, uint32_t n, uint8_t *dst, uint32_t dn) {
  uint32_t ip = 0, op = 0;
  while (ip < n) {
    uint32_t tok = src[ip++], lit = tok >> 4, ml = tok & 15;
    if (lit == 15) { uint32_t b; do { if (ip >= n) return false; b = src[ip++]; lit += b; } while (b == 255); }
    if (ip + lit > n || op + lit > dn) return false;
    memcpy(dst + op, src + ip, lit); ip += lit; op += lit;
    if (ip >= n) break;                                   /* ultima sequencia: so literais */
    if (ip + 2 > n) return false;
    uint32_t off = src[ip] | (uint32_t)src[ip + 1] << 8; ip += 2;
    if (ml == 15) { uint32_t b; do { if (ip >= n) return false; b = src[ip++]; ml += b; } while (b == 255); }
    ml += 4;
    if (off == 0 || off > op || op + ml > dn) return false;
    uint8_t *d = dst + op; const uint8_t *r = d - off;
    if (off >= ml) memcpy(d, r, ml); else for (uint32_t k = 0; k < ml; k++) d[k] = r[k];
    op += ml;
  }
  return op == dn;
}
static void cache_trim(const void *keep);

typedef struct {
  bool used; GLTexImage img; void *h; bool linear, repeat; TileGrid *grid; float su, sv, ou, ov; size_t bytes;
  /* cache de texturas (TCB_TEXCACHE_KB / TCB_LOWMEM): indices CLUT8 comprimidos em RAM; o handle do backend e recriado sob demanda */
  uint8_t *z; uint32_t zlen; uint8_t zkind; uint32_t *zclut; int znclut; uint32_t lastUse; size_t resBytes;
} Tex;
#define MAX_TEX 1024
static Tex g_tex[MAX_TEX]; static GLuint g_bound;

static void tex_cache_load(Tex *x) {
  size_t n = (size_t)x->img.pw * x->img.ph;
  uint8_t *idx = NULL;
  if (x->zkind == 1) {                                   /* PTXC: o proprio zlib do arquivo */
    int outn = 0; idx = (uint8_t *)stbi_zlib_decode_malloc((const char *)x->z, (int)x->zlen, &outn);
    if (idx && (size_t)outn < n) { free(idx); idx = NULL; }
  } else {
    idx = (uint8_t *)malloc(n);
    if (idx && !lz_unpack(x->z, x->zlen, idx, (uint32_t)n)) { free(idx); idx = NULL; }
  }
  if (!idx) { Log_wf("texcache", "falha ao descomprimir %dx%d", x->img.pw, x->img.ph); return; }
  GLTexImage im = x->img; im.data = NULL; im.idx = idx; im.clut = x->zclut; im.nclut = x->znclut;
  PROF_BEGIN(PROF_TEX); x->h = g_gl_backend->tex_create(&im); PROF_END(PROF_TEX); ap_prof_ntex++; ap_texcache_loads++;
  free(idx);
  if (x->h) { x->resBytes = n + 1024; g_cacheBytes += x->resBytes; }
  cache_trim(x);
}
/* Descarrega as texturas do cache usadas ha mais tempo ate caber no orcamento (nunca as do quadro atual). */
static void cache_trim(const void *keep) {
  while (g_cacheBytes > (size_t)g_cacheBudget) {
    Tex *old = NULL;
    for (int i = 1; i < MAX_TEX; i++) { Tex *x = &g_tex[i];
      if (x->used && x->z && x->h && x != keep && (uint32_t)(g_frameNo - x->lastUse) >= 2 && (!old || (int32_t)(x->lastUse - old->lastUse) < 0)) old = x; }
    if (!old) break;
    g_gl_backend->tex_destroy(old->h); old->h = NULL;
    g_cacheBytes -= old->resBytes; old->resBytes = 0;
  }
}
/* Poe uma textura CLUT8 recem-criada (img com idx/clut) no cache. zlib != NULL: indices ja comprimidos (PTXC). */
static bool tex_cache_adopt(Tex *x, const GLTexImage *im, const uint8_t *zlib, uint32_t zlibLen) {
  if (!cache_on() || !g_gl_backend || !im->idx || !im->clut || (size_t)im->pw * im->ph < 128 * 128) return false;
  size_t n = (size_t)im->pw * im->ph;
  uint32_t zl = 0; uint8_t *z;
  if (zlib) { z = (uint8_t *)malloc(zlibLen); if (z) memcpy(z, zlib, zlibLen); zl = zlibLen; }
  else z = lz_pack(im->idx, (uint32_t)n, &zl);
  uint32_t *clut = (uint32_t *)malloc(256 * sizeof *clut);
  if (!z || !clut) { free(z); free(clut); return false; }
  memcpy(clut, im->clut, (size_t)(im->nclut < 256 ? im->nclut : 256) * 4);
  x->z = z; x->zlen = zl; x->zkind = zlib ? 1 : 0; x->zclut = clut; x->znclut = im->nclut < 256 ? im->nclut : 256;
  x->img = *im; x->img.data = NULL; x->img.idx = NULL; x->img.clut = NULL;
  g_cacheZBytes += zl + 1024;
  PROF_BEGIN(PROF_TEX); x->h = g_gl_backend->tex_create(im); PROF_END(PROF_TEX); ap_prof_ntex++;
  x->lastUse = g_frameNo;
  if (x->h) { x->resBytes = n + 1024; g_cacheBytes += x->resBytes; }
  cache_trim(x);
  return true;
}

/* ---------- texturas identicas compartilhadas ----------
 * O jogo carrega o mesmo recurso em varios slots (ex.: card000 nos slots 6..13 do baralho padrao do Treinamento):
 * cada slot cria a sua textura GL com os mesmos pixels. No Android isso ia para a memoria da GPU; no PSP cada copia
 * custa 512 KB-1 MB do heap de 52 MB e foi o que esgotou a memoria (Invalid Memory Access em SoundEffect_toPcm16).
 * Aqui ids GL diferentes com pixels identicos usam o MESMO handle do backend, com contagem de referencias.
 * Seguro porque a camada nao tem glTexSubImage2D: uma textura nunca muda depois de criada (reenviar = tex_release +
 * criar outra), e filtro/repeticao ficam no Tex de cada id. Chave: tamanho + duas somas de 32 bits sobre os pixels. */
typedef struct { void *h; uint32_t k1, k2; int w, h_, pw, ph, refs; } SharedTex;
static SharedTex g_shared[MAX_TEX]; static int g_nshared;
size_t ap_tex_shared_hits;                               /* estatistica (log/teste) */
static void tex_key(const GLTexImage *im, uint32_t *k1, uint32_t *k2) {
  uint32_t a = 2166136261u, b = 0x9E3779B9u; size_t n = (size_t)im->pw * im->ph;
  if (im->idx) {                                       /* compactada: hash dos indices + paleta */
    for (size_t i = 0; i < n; i++) { uint32_t v = im->idx[i]; a = (a ^ v) * 16777619u; b = (b + v) * 0x85EBCA6Bu; b ^= b >> 13; }
    for (int i = 0; i < im->nclut; i++) { uint32_t v = im->clut[i]; a = (a ^ v) * 16777619u; b = (b + v) * 0x85EBCA6Bu; b ^= b >> 13; }
  } else
  for (size_t i = 0; i < n; i++) { uint32_t v = im->data[i]; a = (a ^ v) * 16777619u; b = (b + v) * 0x85EBCA6Bu; b ^= b >> 13; }
  *k1 = a ^ (uint32_t)n; *k2 = b ^ ((uint32_t)im->w << 16 | (uint32_t)im->h);
}
/* Cria (ou reaproveita) o handle do backend para a imagem; NULL se o backend falhar. */
static void *tex_create_shared(const GLTexImage *im) {
  if (!g_gl_backend) return NULL;
  uint32_t k1, k2; tex_key(im, &k1, &k2);
  for (int i = 0; i < g_nshared; i++) {
    SharedTex *s = &g_shared[i];
    if (s->k1 == k1 && s->k2 == k2 && s->w == im->w && s->h_ == im->h && s->pw == im->pw && s->ph == im->ph) {
      s->refs++; ap_tex_shared_hits++; return s->h;
    }
  }
  PROF_BEGIN(PROF_TEX); void *h = g_gl_backend->tex_create(im); PROF_END(PROF_TEX); ap_prof_ntex++;
  if (h && g_nshared < MAX_TEX) g_shared[g_nshared++] = (SharedTex){ h, k1, k2, im->w, im->h, im->pw, im->ph, 1 };
  return h;
}
void ap_tex_dump(void) {                                   /* diagnostico: texturas vivas no backend (maiores primeiro) */
  bool seen[MAX_TEX] = { false };
  for (int r = 0; r < 40; r++) { int b = -1;
    for (int i = 0; i < g_nshared; i++) if (!seen[i] && (b < 0 || g_shared[i].pw * g_shared[i].ph > g_shared[b].pw * g_shared[b].ph)) b = i;
    if (b < 0) break; seen[b] = true;
    int clut = 0; for (int t = 0; t < MAX_TEX; t++) if (g_tex[t].used && g_tex[t].h == g_shared[b].h) { clut = g_tex[t].bytes < (size_t)g_shared[b].pw * g_shared[b].ph * 2; break; }
    Log_ef("texdump", "%dx%d (pot %dx%d) refs=%d %s", g_shared[b].w, g_shared[b].h_, g_shared[b].pw, g_shared[b].ph, g_shared[b].refs, clut ? "clut8" : "4444/8888");
  }
  Log_ef("texdump", "total %d texturas", g_nshared);
}
static void tex_destroy_shared(void *h) {
  if (!h || !g_gl_backend) return;
  for (int i = 0; i < g_nshared; i++) if (g_shared[i].h == h) {
    if (--g_shared[i].refs > 0) return;
    g_shared[i] = g_shared[--g_nshared]; break;
  }
  g_gl_backend->tex_destroy(h);
}

/* libera uma textura: simples (handle + copia) ou em tiles (um handle por tile) */
static void tex_release(Tex *x) {
  if (x->z) {                                            /* textura do cache */
    if (x->h && g_gl_backend) { g_gl_backend->tex_destroy(x->h); g_cacheBytes -= x->resBytes; }
    g_cacheZBytes -= x->zlen + 1024;
    free(x->z); free(x->zclut); x->z = NULL; x->zclut = NULL; x->zlen = 0; x->resBytes = 0; x->h = NULL; x->bytes = 0;
    return;
  }
  if (x->grid) {
    for (int i = 0; i < x->grid->nx * x->grid->ny; i++)
      { if (x->grid->tiles[i].h && g_gl_backend) g_gl_backend->tex_destroy(x->grid->tiles[i].h); g_tileBytes -= (size_t)x->grid->tiles[i].img.pw * x->grid->tiles[i].img.ph * 4; }
    TileGrid_free(x->grid); free(x->grid); x->grid = NULL;
  } else {
    tex_destroy_shared(x->h);
    GLTex_free(&x->img);
  }
  if (g_texBytes >= x->bytes) g_texBytes -= x->bytes; else g_texBytes = 0;
  x->bytes = 0; x->h = NULL;
}

/* ---------- estado ---------- */
static struct {
  int vpX, vpY, vpW, vpH; bool scissor, blend, texEn, depth, cull, lighting;
  int sx, sy, sw, sh; GLenum bsrc, bdst; float clear[4]; GLenum err;
} S = { .bsrc = GL_ONE, .bdst = GL_ZERO };

bool GLES_init(int w, int h) {
  g_fbW = w; g_fbH = h; S.vpX = 0; S.vpY = 0; S.vpW = w; S.vpH = h; S.sw = w; S.sh = h;
  if (!g_gl_backend) g_gl_backend = gles_backend_gu();
  return g_gl_backend && g_gl_backend->init(w, h);
}
<<<<<<< HEAD
void GLES_beginFrame(void) { g_frameNo++; if (g_gl_backend) g_gl_backend->begin(); }
=======
void GLES_beginFrame(void) { g_frameNo++; gles_stereo_sync(g_fbW, g_fbH); if (g_gl_backend) g_gl_backend->begin(); }
>>>>>>> deec5fe (commit)
void GLES_endFrame(void) { if (g_gl_backend) g_gl_backend->end(); }
void GLES_shutdown(void) {
  for (int i = 0; i < MAX_TEX; i++) if (g_tex[i].used) { tex_release(&g_tex[i]); g_tex[i].used = false; }
  if (g_gl_backend) g_gl_backend->shutdown();
}
static void apply_scissor(void) {
  if (!g_gl_backend) return;
  g_gl_backend->scissor(S.scissor, S.sx, g_fbH - (S.sy + S.sh), S.sw, S.sh);     /* GL: origem embaixo */
}
void glViewport(GLint x, GLint y, GLsizei w, GLsizei h) { S.vpX = x; S.vpY = y; S.vpW = w; S.vpH = h; }
void glScissor(GLint x, GLint y, GLsizei w, GLsizei h) { S.sx = x; S.sy = y; S.sw = w; S.sh = h; apply_scissor(); }
void glClearColor(GLfloat r, GLfloat g, GLfloat b, GLfloat a) { S.clear[0] = r; S.clear[1] = g; S.clear[2] = b; S.clear[3] = a; }
static uint32_t pack(const float *c) {
  uint32_t r = (uint32_t)(fminf(fmaxf(c[0], 0), 1) * 255 + .5f), g = (uint32_t)(fminf(fmaxf(c[1], 0), 1) * 255 + .5f),
           b = (uint32_t)(fminf(fmaxf(c[2], 0), 1) * 255 + .5f), a = (uint32_t)(fminf(fmaxf(c[3], 0), 1) * 255 + .5f);
  return a << 24 | b << 16 | g << 8 | r;
}
void glClear(uint32_t mask) { if (g_gl_backend) g_gl_backend->clear(pack(S.clear), (mask & GL_COLOR_BUFFER_BIT) != 0, (mask & GL_DEPTH_BUFFER_BIT) != 0); }
static bool *cap_ptr(GLenum c) {
  switch (c) { case GL_SCISSOR_TEST: return &S.scissor; case GL_BLEND: return &S.blend; case GL_TEXTURE_2D: return &S.texEn;
               case GL_DEPTH_TEST: return &S.depth; case GL_CULL_FACE: return &S.cull; case GL_LIGHTING: return &S.lighting; default: return NULL; }
}
static void blend_apply(void) { if (g_gl_backend) g_gl_backend->blend(S.blend, S.bsrc, S.bdst); }
void glEnable(GLenum c) { bool *p = cap_ptr(c); if (p) *p = true; if (c == GL_SCISSOR_TEST) apply_scissor(); if (c == GL_BLEND) blend_apply(); }
void glDisable(GLenum c) { bool *p = cap_ptr(c); if (p) *p = false; if (c == GL_SCISSOR_TEST) apply_scissor(); if (c == GL_BLEND) blend_apply(); }
GLboolean glIsEnabled(GLenum c) { bool *p = cap_ptr(c); return p && *p; }
void glBlendFunc(GLenum s, GLenum d) { S.bsrc = s; S.bdst = d; blend_apply(); }
GLenum glGetError(void) { GLenum e = S.err; S.err = 0; return e; }
void glGetIntegerv(GLenum pname, GLint *o) {
  switch (pname) {
    case 0x0BA2: o[0] = S.vpX; o[1] = S.vpY; o[2] = S.vpW; o[3] = S.vpH; break;     /* GL_VIEWPORT */
    case 0x8069: *o = (GLint)g_bound; break;                                        /* GL_TEXTURE_BINDING_2D */
    case 0x0D33: *o = 512; break;                                                   /* GL_MAX_TEXTURE_SIZE */
    default: *o = 0; break;
  }
}
void glPixelStorei(GLenum p, GLint v) { (void)p; (void)v; }
void glActiveTexture(GLenum t) { if (t != 0x84C0) ap_unsupported("glActiveTexture(unidade > 0) - alfa de video/multitextura"); }

/* ---------- texturas ---------- */
void glGenTextures(GLsizei n, GLuint *ids) {
  for (int k = 0; k < n; k++) { ids[k] = 0; for (int i = 1; i < MAX_TEX; i++) if (!g_tex[i].used) { memset(&g_tex[i], 0, sizeof g_tex[i]); g_tex[i].used = true; g_tex[i].linear = true; ids[k] = (GLuint)i; break; } }
}
void glDeleteTextures(GLsizei n, const GLuint *ids) {
  for (int k = 0; k < n; k++) { GLuint i = ids[k]; if (i && i < MAX_TEX && g_tex[i].used) { tex_release(&g_tex[i]); g_tex[i].used = false; if (g_bound == i) g_bound = 0; } }
}
void glBindTexture(GLenum t, GLuint id) { if (t == GL_TEXTURE_2D) g_bound = id < MAX_TEX ? id : 0; else ap_unsupported("glBindTexture(GL_TEXTURE_EXTERNAL_OES)"); }
void glTexParameteri(GLenum t, GLenum p, GLint v) {
  if (t != GL_TEXTURE_2D || !g_bound) return; Tex *x = &g_tex[g_bound];
  if (p == GL_TEXTURE_MAG_FILTER || p == GL_TEXTURE_MIN_FILTER) x->linear = (v != GL_NEAREST);
  if (p == GL_TEXTURE_WRAP_S) x->repeat = (v == GL_REPEAT);
}
void glTexImage2D(GLenum t, GLint lvl, GLint ifmt, GLsizei w, GLsizei h, GLint b, GLenum fmt, GLenum type, const void *px) {
  (void)ifmt; (void)b; if (t != GL_TEXTURE_2D || lvl != 0 || !g_bound) return;
  if (type != GL_UNSIGNED_BYTE) { ap_unsupported("glTexImage2D(tipo != UNSIGNED_BYTE)"); return; }
  Tex *x = &g_tex[g_bound]; tex_release(x);
  if (w > TILE_MAX || h > TILE_MAX) {                  /* acima de 512: divide em tiles, o jogo nao muda */
    x->grid = malloc(sizeof *x->grid);
    if (!x->grid || !TileGrid_build(x->grid, px, w, h, fmt)) { free(x->grid); x->grid = NULL; S.err = 0x0505; return; }
    if (g_gl_backend) for (int i = 0; i < x->grid->nx * x->grid->ny; i++) {
      TexTile *tt = &x->grid->tiles[i]; g_tileBytes += (size_t)tt->img.pw * tt->img.ph * 4; PROF_BEGIN(PROF_TEX); tt->h = g_gl_backend->tex_create(&tt->img); PROF_END(PROF_TEX); ap_prof_ntex++;
      free(tt->img.data); tt->img.data = NULL;         /* o backend ja tem a copia */
    }
    return;
  }
  if (!GLTex_prepare(&x->img, px, w, h, fmt)) { S.err = 0x0505; return; }          /* GL_OUT_OF_MEMORY */
  { UVMap uv; size_t by; tex_compact(&x->img, &uv, &by); x->su = uv.su; x->sv = uv.sv; x->ou = uv.ou; x->ov = uv.ov; x->bytes = by; g_texBytes += by; }
  if (x->img.idx) { GLTexImage im = x->img; if (tex_cache_adopt(x, &im, NULL, 0)) { g_texBytes -= x->bytes; x->bytes = 0; free(im.idx); free(im.clut); free(im.data); return; } }
  x->h = tex_create_shared(&x->img);
  if (x->h) { free(x->img.data); x->img.data = NULL; free(x->img.idx); x->img.idx = NULL; free(x->img.clut); x->img.clut = NULL; }   /* o backend ja tem a copia: poupa RAM */
}
/* Bitmap ARGB -> textura GU sem criar um buffer RGBA intermediario.
 * No caminho <=512px isso elimina uma copia completa de 4 bytes/pixel do pico de RAM.
 * O backend PSP ainda converte o buffer temporario ABGR8888 para RGBA4444 e o libera. */
static bool tex_image_bitmap_direct(GLenum target, GLint level, const Bitmap *bmp) {
  if (target != GL_TEXTURE_2D || level != 0 || !g_bound || bmp->width <= 0 || bmp->height <= 0 ||
      bmp->width > 512 || bmp->height > 512) return false;
  if ((size_t)bmp->width > SIZE_MAX / (size_t)bmp->height) { S.err = 0x0505; return true; }
  int pw = pow2(bmp->width), ph = pow2(bmp->height);
  if (pw < 8) pw = 8; if (ph < 8) ph = 8;
  if ((size_t)pw > SIZE_MAX / (size_t)ph || (size_t)pw * (size_t)ph > SIZE_MAX / sizeof(uint32_t)) { S.err = 0x0505; return true; }
  uint32_t *dst = (uint32_t *)calloc((size_t)pw * (size_t)ph, sizeof(uint32_t));
  if (!dst) { S.err = 0x0505; return true; }
  for (int y = 0; y < bmp->height; ++y) for (int x = 0; x < bmp->width; ++x) {
    uint32_t c = bmp->pixels[(size_t)y * (size_t)bmp->width + (size_t)x];
    uint32_t a = c >> 24, r = (c >> 16) & 255u, g = (c >> 8) & 255u, bl = c & 255u;
    if (a != 255u) { r = (r * a + 127u) / 255u; g = (g * a + 127u) / 255u; bl = (bl * a + 127u) / 255u; }
    dst[(size_t)y * (size_t)pw + (size_t)x] = (a << 24) | (bl << 16) | (g << 8) | r;
  }
  Tex *x = &g_tex[g_bound]; tex_release(x);
  GLTexImage image = { .data = dst, .w = bmp->width, .h = bmp->height, .pw = pw, .ph = ph };
  { UVMap uv; size_t by; tex_compact(&image, &uv, &by); x->su = uv.su; x->sv = uv.sv; x->ou = uv.ou; x->ov = uv.ov; x->bytes = by; g_texBytes += by; }
  if (image.idx && tex_cache_adopt(x, &image, NULL, 0)) { g_texBytes -= x->bytes; x->bytes = 0; x->grid = NULL; free(image.data); free(image.idx); free(image.clut); return true; }
  x->h = tex_create_shared(&image);
  /* submit() mapeia os UVs por su/sv/ou/ov (escala + deslocamento do recorte): sem isto era 0/0 = NaN e a textura saia ilegivel. */
  x->img = image; x->img.data = NULL; x->img.idx = NULL; x->img.clut = NULL; x->grid = NULL;
  free(image.data); free(image.idx); free(image.clut);
  if (!x->h) S.err = 0x0505;
  return true;
}
/* Textura PTXC (ver Tools/tcb_convert_assets.py): o recorte e a paleta ja vieram prontos; so descomprime os indices e cria a textura.
 * O resultado e o mesmo estado que tex_compact() deixaria (idx/clut, UV com escala+deslocamento do recorte). */
static inline uint32_t rd32(const uint8_t *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }
static inline int rd16(const uint8_t *p) { return p[0] | p[1] << 8; }
bool GLUtils_texImagePtxc(const uint8_t *d, int len) {
  if (!g_bound || len < 28 || memcmp(d, "PTXC", 4) != 0 || d[4] != 1) return false;
  int w = rd16(d + 6), h = rd16(d + 8), x0 = rd16(d + 10), y0 = rd16(d + 12), cw = rd16(d + 14), ch = rd16(d + 16);
  int pw = rd16(d + 18), ph = rd16(d + 20), n = rd16(d + 22);
  if (n < 1 || n > 256 || w < 1 || h < 1 || cw < 1 || ch < 1 || cw > pw || ch > ph || x0 + cw > w || y0 + ch > h || pw > 512 || ph > 512) return false;
  if (len < 28 + 4 * n) return false;
  uint32_t zl = rd32(d + 24 + 4 * n); if ((int64_t)zl > (int64_t)len - 28 - 4 * n) return false;
  int outn = 0; uint8_t *idx = (uint8_t *)stbi_zlib_decode_malloc((const char *)d + 28 + 4 * n, (int)zl, &outn);
  if (!idx) { S.err = 0x0505; return true; }
  if (outn < pw * ph) { free(idx); return false; }
  uint32_t *clut = (uint32_t *)calloc(256, sizeof *clut);
  if (!clut) { free(idx); S.err = 0x0505; return true; }
  for (int i = 0; i < n; i++) clut[i] = rd32(d + 24 + 4 * i);
  Tex *x = &g_tex[g_bound]; tex_release(x);
  GLTexImage im = { .data = NULL, .w = cw, .h = ch, .pw = pw, .ph = ph, .idx = idx, .clut = clut, .nclut = n };
  x->su = (float)w / pw; x->sv = (float)h / ph; x->ou = -(float)x0 / pw; x->ov = -(float)y0 / ph;
  x->grid = NULL;
  if (tex_cache_adopt(x, &im, d + 28 + 4 * n, zl)) { free(idx); free(clut); return true; }
  x->bytes = (size_t)pw * ph + 512; g_texBytes += x->bytes;
  x->h = tex_create_shared(&im);
  x->img = im; x->img.idx = NULL; x->img.clut = NULL; x->grid = NULL;
  free(idx); free(clut);
  if (!x->h) S.err = 0x0505;
  return true;
}
void GLUtils_texImage2D(GLenum t, GLint lvl, const Bitmap *bmp, GLint b) {
  if (!bmp || bmp->recycled || !bmp->pixels) return;
  if (tex_image_bitmap_direct(t, lvl, bmp)) return;
  size_t n = (size_t)bmp->width * (size_t)bmp->height;
  if (bmp->width <= 0 || bmp->height <= 0 || n > SIZE_MAX / 4) { S.err = 0x0505; return; }
  uint8_t *rgba = (uint8_t *)malloc(n * 4); if (!rgba) { S.err = 0x0505; return; }
  /* Caminho tiled (>512): preserva a conversao existente, mas valida o tamanho antes da alocacao. */
  for (size_t i = 0; i < n; i++) {
    uint32_t c = bmp->pixels[i], a = c >> 24;
    uint32_t r = (c >> 16) & 0xFF, g = (c >> 8) & 0xFF, bl = c & 0xFF;
    if (a != 255) { r = (r * a + 127) / 255; g = (g * a + 127) / 255; bl = (bl * a + 127) / 255; }
    rgba[i*4] = (uint8_t)r; rgba[i*4+1] = (uint8_t)g; rgba[i*4+2] = (uint8_t)bl; rgba[i*4+3] = (uint8_t)a;
  }
  glTexImage2D(t, lvl, GL_RGBA, bmp->width, bmp->height, b, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
  free(rgba);
}

/* ---------- shaders emulados ---------- */
typedef struct { bool used; int kind; } Shader_; static Shader_ g_sh[64];
enum { A_POS = 1, A_TEX, A_COL, A_NORMAL, U_MVP = 10, U_MV, U_TEXTURE, U_COLOR, U_USETEX, U_OTHER = 99 };
typedef struct { bool used, linked; } Prog; static Prog g_prog[32]; static GLuint g_cur;
GLuint glCreateShader(GLenum type) { (void)type; for (int i = 1; i < 64; i++) if (!g_sh[i].used) { g_sh[i].used = true; return (GLuint)i; } return 0; }
void glShaderSource(GLuint s, const char *src) { (void)s; (void)src; }
void glCompileShader(GLuint s) { (void)s; }
void glGetShaderiv(GLuint s, GLenum p, GLint *o) { (void)s; *o = (p == GL_COMPILE_STATUS) ? GL_TRUE : 0; }
void glDeleteShader(GLuint s) { if (s < 64) g_sh[s].used = false; }
GLuint glCreateProgram(void) { for (int i = 1; i < 32; i++) if (!g_prog[i].used) { g_prog[i].used = true; g_prog[i].linked = false; return (GLuint)i; } return 0; }
void glAttachShader(GLuint p, GLuint s) { (void)p; (void)s; }
void glLinkProgram(GLuint p) { if (p < 32) g_prog[p].linked = true; }
void glGetProgramiv(GLuint p, GLenum pn, GLint *o) { *o = (pn == GL_LINK_STATUS && p < 32 && g_prog[p].linked) ? GL_TRUE : 0; }
void glUseProgram(GLuint p) { g_cur = p; }
void glDeleteProgram(GLuint p) { if (p < 32) g_prog[p].used = false; }
GLint glGetUniformLocation(GLuint p, const char *n) {
  (void)p;
  if (!strcmp(n, "u_mvpMatrix") || !strcmp(n, "uMVP")) return U_MVP;
  if (!strcmp(n, "u_texture") || !strcmp(n, "uTexture")) return U_TEXTURE;
  if (!strcmp(n, "u_glColor") || !strcmp(n, "uColor")) return U_COLOR;
  if (!strcmp(n, "u_useTexture") || !strcmp(n, "uUseTex")) return U_USETEX;
  if (!strcmp(n, "uMV") || !strcmp(n, "uNormalMat") || !strcmp(n, "uLighting") || !strncmp(n, "uLight", 6) || !strncmp(n, "uMat", 4) ||
      !strcmp(n, "uGlobalAmbient") || !strcmp(n, "uPointSize") || !strcmp(n, "uAlphaOn") || !strcmp(n, "uAlphaFunc") || !strcmp(n, "uAlphaRef")) return U_OTHER;   /* aceitos, ignorados (sem iluminacao) */
  Log_wf("GLES", "uniform desconhecido: %s", n); return -1;
}
GLint glGetAttribLocation(GLuint p, const char *n) {
  (void)p;
  if (!strcmp(n, "a_position") || !strcmp(n, "aPos")) return A_POS;
  if (!strcmp(n, "a_texCoord") || !strcmp(n, "aTex")) return A_TEX;
  if (!strcmp(n, "a_color") || !strcmp(n, "aColor")) return A_COL;
  if (!strcmp(n, "aNormal")) return A_NORMAL;
  Log_wf("GLES", "atributo desconhecido: %s", n); return -1;
}

typedef struct { bool en; GLint size; GLenum type; GLsizei stride; const void *ptr; bool norm; float cur[4]; } AttrPtr;
static AttrPtr g_at[5];                     /* indices A_POS..A_NORMAL */
static float g_mvp[16] = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1}, g_ucolor[4] = {1,1,1,1}; static int g_useTex;
void glUniform1i(GLint l, GLint v) { if (l == U_USETEX) g_useTex = v; }
void glUniform1f(GLint l, GLfloat v) { if (l == U_USETEX) g_useTex = v > 0.5f; }
void glUniform4f(GLint l, GLfloat a, GLfloat b, GLfloat c, GLfloat d) { if (l == U_COLOR) { g_ucolor[0] = a; g_ucolor[1] = b; g_ucolor[2] = c; g_ucolor[3] = d; } }
void glUniform4fv(GLint l, GLsizei n, const GLfloat *v) { (void)n; if (l == U_COLOR) memcpy(g_ucolor, v, sizeof g_ucolor); }
void glUniformMatrix4fv(GLint l, GLsizei n, GLboolean tr, const GLfloat *m) {
  (void)n; if (l != U_MVP) return;
  if (!tr) memcpy(g_mvp, m, sizeof g_mvp); else for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) g_mvp[c * 4 + r] = m[r * 4 + c];
}
void glEnableVertexAttribArray(GLuint i) { if (i >= 1 && i <= 4) g_at[i].en = true; }
void glDisableVertexAttribArray(GLuint i) { if (i >= 1 && i <= 4) g_at[i].en = false; }
void glVertexAttribPointer(GLuint i, GLint size, GLenum type, GLboolean norm, GLsizei stride, const void *p) {
  if (i < 1 || i > 4) return; g_at[i].size = size; g_at[i].type = type; g_at[i].norm = norm; g_at[i].stride = stride; g_at[i].ptr = p;
}
void glVertexAttrib4f(GLuint i, GLfloat x, GLfloat y, GLfloat z, GLfloat w) { if (i >= 1 && i <= 4) { g_at[i].cur[0] = x; g_at[i].cur[1] = y; g_at[i].cur[2] = z; g_at[i].cur[3] = w; } }

/* le o componente k do vertice idx como float */
static float rd(const AttrPtr *a, int idx, int k) {
  int csz = a->type == GL_FLOAT ? 4 : a->type == GL_SHORT || a->type == GL_UNSIGNED_SHORT ? 2 : 1;
  int stride = a->stride ? a->stride : a->size * csz;
  const uint8_t *p = (const uint8_t *)a->ptr + (size_t)idx * stride + (size_t)k * csz;
  switch (a->type) {
    case GL_FLOAT: { float f; memcpy(&f, p, 4); return f; }
    case GL_SHORT: { int16_t s; memcpy(&s, p, 2); return a->norm ? s / 32767.f : (float)s; }
    case GL_UNSIGNED_SHORT: { uint16_t s; memcpy(&s, p, 2); return a->norm ? s / 65535.f : (float)s; }
    case GL_UNSIGNED_BYTE: return a->norm ? *p / 255.f : (float)*p;
    default: return 0;
  }
}
void GLVert_project(GLVertex *o, const float *pos, int sz, const float *m, int vx, int vy, int vw, int vh, int fbH) {
  float x = pos[0], y = pos[1], z = sz > 2 ? pos[2] : 0, w = sz > 3 ? pos[3] : 1;
  float cx = m[0]*x + m[4]*y + m[8]*z + m[12]*w, cy = m[1]*x + m[5]*y + m[9]*z + m[13]*w, cw = m[3]*x + m[7]*y + m[11]*z + m[15]*w;
  if (cw == 0) cw = 1e-6f;
  float nx = cx / cw, ny = cy / cw;
  o->x = vx + (nx * .5f + .5f) * vw;
  o->y = (float)fbH - (vy + (ny * .5f + .5f) * vh);              /* inverte Y: GL origem embaixo, GU em cima */
  o->z = 0;
}
#define MAX_BATCH 4096
static GLVertex g_vb[MAX_BATCH];

/* ---- texturas em tiles: triangulos recortados por tile (ver gles_tiles.h) ---- */
static GLVertex g_tri[3 * MAX_BATCH];            /* triangulos apos expandir strip/fan */
static GLVertex g_tscr[384];                     /* vertices de trabalho do recorte */
typedef struct { bool linear; } TileDrawCtx;
static void tiled_flush(void *u, const TexTile *tt, const GLVertex *v, int n) {
  if (!tt->h || !g_gl_backend) return;
  g_gl_backend->tex_bind(tt->h, ((TileDrawCtx *)u)->linear, false);   /* GU_REPEAT nao suportado em tiles */
  PROF_BEGIN(PROF_GPU); g_gl_backend->draw(GL_TRIANGLES, v, n, true); PROF_END(PROF_GPU);
}
/* Recorte na tela: so triangulos (ou partes) dentro do viewport vao para os tiles.
 * Partes fora nao geram triangulos na GU nem trocam de tile. */
static GLVertex g_clip[3 * 64];                    /* buffer de saida do recorte (ate 64 triangulos por lote) */
static void draw_tiled(GLenum mode, int count, const Tex *t) {
  int n = TileGrid_expand(mode, g_vb, count, g_tri);
  if (!n) return;                                 /* linhas/pontos com textura tiled nao sao desenhados */
  TileDrawCtx ctx = { t->linear };
  float x0 = (float)S.vpX, x1 = (float)(S.vpX + S.vpW);
  float y0 = (float)(g_fbH - (S.vpY + S.vpH)), y1 = (float)(g_fbH - S.vpY);
  int cnt = 0;
  for (int i = 0; i + 2 < n; i += 3) {
    GLVertex tmp[15];
    int k = TileClip_triangle(&g_tri[i], x0, y0, x1, y1, tmp);
    if (!k) continue;
    if (cnt + k > (int)(sizeof g_clip / sizeof g_clip[0])) {
      TileGrid_draw(t->grid, g_clip, cnt / 3, g_tscr, 384, tiled_flush, &ctx); cnt = 0;
    }
    for (int m = 0; m < k; m++) g_clip[cnt + m] = tmp[m];
    cnt += k;
  }
  if (cnt) TileGrid_draw(t->grid, g_clip, cnt / 3, g_tscr, 384, tiled_flush, &ctx);
}
typedef struct { AttrPtr pos, tex, col; bool useTexArray, useColArray, textured; float color[4]; const float *mvp; } DrawCfg;

static uint32_t read_index(const void *idx, GLenum type, int i) {
  if (type == GL_UNSIGNED_SHORT) { uint16_t v; memcpy(&v, (const uint8_t *)idx + i * 2, 2); return v; }
  if (type == GL_UNSIGNED_BYTE) return ((const uint8_t *)idx)[i];
  uint32_t v; memcpy(&v, (const uint8_t *)idx + i * 4, 4); return v;
}
static void submit(GLenum mode, int count, int first, const void *indices, GLenum itype, const DrawCfg *c) {
  if (!g_gl_backend || count <= 0 || !c->pos.ptr) return;
  if (count > MAX_BATCH) {
    Log_wf("GLES", "draw com %d vertices > %d: truncado", count, MAX_BATCH);
    count = mode == GL_TRIANGLES ? (MAX_BATCH / 3) * 3 : mode == GL_LINES ? (MAX_BATCH / 2) * 2 : MAX_BATCH;
  }
  Tex *t = (c->textured && g_bound && g_tex[g_bound].used && (g_tex[g_bound].h || g_tex[g_bound].grid || g_tex[g_bound].z)) ? &g_tex[g_bound] : NULL;
  if (t && t->z) { t->lastUse = g_frameNo; if (!t->h) tex_cache_load(t); if (!t->h) t = NULL; }
  float su = t && !t->grid ? t->su : 1.f, sv = t && !t->grid ? t->sv : 1.f, ou = t && !t->grid ? t->ou : 0.f, ov = t && !t->grid ? t->ov : 0.f;
  uint32_t flat = pack(c->color);
  for (int i = 0; i < count; i++) {
    int vi = indices ? (int)read_index(indices, itype, i) : first + i; float p[4] = {0, 0, 0, 1};
    for (int k = 0; k < c->pos.size && k < 4; k++) p[k] = rd(&c->pos, vi, k);
    GLVertex *o = &g_vb[i]; GLVert_project(o, p, c->pos.size, c->mvp, S.vpX, S.vpY, S.vpW, S.vpH, g_fbH);
    o->u = o->v = 0; if (t && c->useTexArray && c->tex.ptr) { o->u = rd(&c->tex, vi, 0) * su + ou; o->v = rd(&c->tex, vi, 1) * sv + ov; }
    if (c->useColArray && c->col.ptr) {
      float col[4] = {1, 1, 1, 1}; for (int k = 0; k < c->col.size && k < 4; k++) col[k] = rd(&c->col, vi, k);
      if (t) for (int k = 0; k < 4; k++) col[k] *= c->color[k];                  /* textura * (cor do vertice * cor global) */
      o->color = pack(col);
    } else o->color = flat;
  }
  if (t && t->grid) { draw_tiled(mode, count, t); return; }
  if (t) g_gl_backend->tex_bind(t->h, t->linear, t->repeat);
  PROF_BEGIN(PROF_GPU); g_gl_backend->draw(mode, g_vb, count, t != NULL); PROF_END(PROF_GPU);
}
void glDrawArrays(GLenum mode, GLint first, GLsizei count) {
  DrawCfg c = { .pos = g_at[A_POS], .tex = g_at[A_TEX], .col = g_at[A_COL], .mvp = g_mvp, .color = { g_ucolor[0], g_ucolor[1], g_ucolor[2], g_ucolor[3] } };
  c.useTexArray = g_at[A_TEX].en; c.useColArray = g_at[A_COL].en && !g_useTex; c.textured = g_useTex != 0;
  if (!g_at[A_POS].en) return; submit(mode, count, first, NULL, 0, &c);
}
void glDrawElements(GLenum mode, GLsizei count, GLenum type, const void *idx) {
  DrawCfg c = { .pos = g_at[A_POS], .tex = g_at[A_TEX], .col = g_at[A_COL], .mvp = g_mvp, .color = { g_ucolor[0], g_ucolor[1], g_ucolor[2], g_ucolor[3] } };
  c.useTexArray = g_at[A_TEX].en; c.useColArray = g_at[A_COL].en && !g_useTex; c.textured = g_useTex != 0;
  if (!g_at[A_POS].en) return; submit(mode, count, 0, idx, type, &c);
}

/* ---------- GL10 (pipeline fixo) ---------- */
static struct {
  float mv[8][16], pr[8][16]; int mvTop, prTop; GLenum mode; float color[4];
  bool vArr, cArr, tArr; AttrPtr v, c, t;
} F;
static bool f_init;
static void f_ensure(void) {
  if (f_init) return; f_init = true; GLMatrix_setIdentityM(F.mv[0], 0); GLMatrix_setIdentityM(F.pr[0], 0);
  F.mode = GL_MODELVIEW; F.color[0] = F.color[1] = F.color[2] = F.color[3] = 1.f;
}
static float *cur(void) { f_ensure(); return F.mode == GL_PROJECTION ? F.pr[F.prTop] : F.mv[F.mvTop]; }
void GL10_glMatrixMode(GLenum m) { f_ensure(); F.mode = m; }
void GL10_glLoadIdentity(void) { GLMatrix_setIdentityM(cur(), 0); }
void GL10_glPushMatrix(void) {
  f_ensure(); if (F.mode == GL_PROJECTION) { if (F.prTop < 7) { memcpy(F.pr[F.prTop + 1], F.pr[F.prTop], 64); F.prTop++; } }
  else if (F.mvTop < 7) { memcpy(F.mv[F.mvTop + 1], F.mv[F.mvTop], 64); F.mvTop++; }
}
void GL10_glPopMatrix(void) { f_ensure(); if (F.mode == GL_PROJECTION) { if (F.prTop > 0) F.prTop--; } else if (F.mvTop > 0) F.mvTop--; }
void GL10_glTranslatef(GLfloat x, GLfloat y, GLfloat z) { GLMatrix_translateM(cur(), 0, x, y, z); }
void GL10_glScalef(GLfloat x, GLfloat y, GLfloat z) { GLMatrix_scaleM(cur(), 0, x, y, z); }
void GL10_glRotatef(GLfloat a, GLfloat x, GLfloat y, GLfloat z) { GLMatrix_rotateM(cur(), 0, a, x, y, z); }
void GL10_glOrthof(GLfloat l, GLfloat r, GLfloat b, GLfloat t, GLfloat n, GLfloat f) {
  float o[16]; GLMatrix_orthoM(o, 0, l, r, b, t, n, f); GLMatrix_multiplyMM(cur(), 0, cur(), 0, o, 0);       /* glOrtho multiplica a corrente */
}
void GL10_glColor4f(GLfloat r, GLfloat g, GLfloat b, GLfloat a) { f_ensure(); F.color[0] = r; F.color[1] = g; F.color[2] = b; F.color[3] = a; }
static void cs(GLenum a, bool v) { f_ensure(); if (a == GL_VERTEX_ARRAY) F.vArr = v; else if (a == GL_COLOR_ARRAY) F.cArr = v; else if (a == GL_TEXTURE_COORD_ARRAY) F.tArr = v; }
void GL10_glEnableClientState(GLenum a) { cs(a, true); }
void GL10_glDisableClientState(GLenum a) { cs(a, false); }
void GL10_glVertexPointer(GLint sz, GLenum ty, GLsizei st, const void *p) { f_ensure(); F.v = (AttrPtr){ .en = true, .size = sz, .type = ty, .stride = st, .ptr = p }; }
void GL10_glTexCoordPointer(GLint sz, GLenum ty, GLsizei st, const void *p) { f_ensure(); F.t = (AttrPtr){ .en = true, .size = sz, .type = ty, .stride = st, .ptr = p }; }
void GL10_glColorPointer(GLint sz, GLenum ty, GLsizei st, const void *p) { f_ensure(); F.c = (AttrPtr){ .en = true, .size = sz, .type = ty, .stride = st, .ptr = p, .norm = ty == GL_UNSIGNED_BYTE }; }
void GL10_glNormalPointer(GLenum ty, GLsizei st, const void *p) { (void)ty; (void)st; (void)p; }
void GL10_glLightfv(GLenum light, GLenum pname, const GLfloat *v) { (void)light; (void)pname; (void)v; ap_unsupported("glLightfv/iluminacao (cores de vertice sao usadas sem luz)"); }
static void f_draw(GLenum mode, int count, int first, const void *idx, GLenum it) {
  f_ensure(); if (!F.vArr) return;
  float mvp[16]; GLMatrix_multiplyMM(mvp, 0, F.pr[F.prTop], 0, F.mv[F.mvTop], 0);
  DrawCfg c = { .pos = F.v, .tex = F.t, .col = F.c, .mvp = mvp, .useTexArray = F.tArr, .useColArray = F.cArr, .textured = S.texEn && F.tArr };
  memcpy(c.color, F.color, sizeof c.color);
  if (c.textured && c.useColArray) { /* cor do vertice modula a textura: submit() ja multiplica por c.color */ }
  submit(mode, count, first, idx, it, &c);
}
void GL10_glDrawArrays(GLenum mode, GLint first, GLsizei count) { f_draw(mode, count, first, NULL, 0); }
void GL10_glDrawElements(GLenum mode, GLsizei count, GLenum type, const void *idx) { f_draw(mode, count, 0, idx, type); }
