#include "android_psp.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <strings.h>
#include "stb_image.h"
#include "stb_image_write.h"

/* ---------------- Color ---------------- */
ColorInt Color_parseColor(const char *s, void *unused) {
  (void)unused;
  static const struct { const char *n; ColorInt c; } names[] = {
    {"black",0xFF000000},{"white",0xFFFFFFFF},{"red",0xFFFF0000},{"green",0xFF00FF00},{"blue",0xFF0000FF},
    {"yellow",0xFFFFFF00},{"cyan",0xFF00FFFF},{"magenta",0xFFFF00FF},{"gray",0xFF888888},{"grey",0xFF888888},
    {"lightgray",0xFFCCCCCC},{"darkgray",0xFF444444},{"transparent",0x00000000}};
  if (!s) return Color_WHITE;
  if (s[0] == '#') {
    size_t n = strlen(s + 1); char *end; if (n != 6 && n != 8) return Color_WHITE;
    unsigned long v = strtoul(s + 1, &end, 16); if (*end) return Color_WHITE;
    return (n == 6) ? (0xFF000000u | (uint32_t)v) : (uint32_t)v;
  }
  for (size_t i = 0; i < sizeof names / sizeof *names; i++) if (!strcasecmp(s, names[i].n)) return names[i].c;
  return Color_WHITE;
}
void Color_colorToHSV(ColorInt c, float hsv[3]) {
  float r = Color_red(c) / 255.f, g = Color_green(c) / 255.f, b = Color_blue(c) / 255.f;
  float mx = fmaxf(r, fmaxf(g, b)), mn = fminf(r, fminf(g, b)), d = mx - mn, h = 0;
  if (d > 0) {
    if (mx == r) h = fmodf((g - b) / d, 6.f); else if (mx == g) h = (b - r) / d + 2.f; else h = (r - g) / d + 4.f;
    h *= 60.f; if (h < 0) h += 360.f;
  }
  hsv[0] = h; hsv[1] = mx > 0 ? d / mx : 0; hsv[2] = mx;
}
ColorInt Color_HSVToColor(int alpha, const float hsv[3]) {
  float h = fmodf(hsv[0], 360.f); if (h < 0) h += 360.f;
  float s = hsv[1], v = hsv[2], c = v * s, x = c * (1 - fabsf(fmodf(h / 60.f, 2.f) - 1)), m = v - c, r, g, b;
  int k = (int)(h / 60.f);
  switch (k) { case 0: r=c; g=x; b=0; break; case 1: r=x; g=c; b=0; break; case 2: r=0; g=c; b=x; break;
               case 3: r=0; g=x; b=c; break; case 4: r=x; g=0; b=c; break; default: r=c; g=0; b=x; }
  return Color_argb(alpha, (int)((r + m) * 255 + .5f), (int)((g + m) * 255 + .5f), (int)((b + m) * 255 + .5f));
}

/* ---------------- Bitmap ---------------- */
size_t ap_bmp_bytes;                                   /* estatistica: pixels de Bitmaps vivos */
Bitmap *Bitmap_createBitmap(int w, int h, BitmapConfig cfg) {
  if (w <= 0 || h <= 0) { Log_e("Bitmap", "createBitmap: tamanho invalido"); return NULL; }
  Bitmap *b = calloc(1, sizeof *b); if (!b) return NULL;
#ifdef TCB_NDS
  if ((size_t)w * h >= 65536) Log_wf("Bitmap", "grande: %dx%d (%d KB) lr=%08x", w, h, (int)((size_t)w * h * 4 >> 10), (unsigned)__builtin_return_address(0));
#endif
  b->pixels = calloc((size_t)w * h, 4);
  if (!b->pixels) { free(b); Log_e("Bitmap", "sem memoria"); return NULL; }
  b->width = w; b->height = h; b->config = cfg; ap_bmp_bytes += (size_t)w * h * 4; return b;
}
Bitmap *Bitmap_createBitmapSub(const Bitmap *s, int x, int y, int w, int h) {
  if (!s || s->recycled || x < 0 || y < 0 || w <= 0 || h <= 0 || x + w > s->width || y + h > s->height) return NULL;
  Bitmap *b = Bitmap_createBitmap(w, h, s->config); if (!b) return NULL;
  for (int j = 0; j < h; j++) memcpy(b->pixels + (size_t)j * w, s->pixels + (size_t)(y + j) * s->width + x, (size_t)w * 4);
  return b;
}
Bitmap *Bitmap_createBitmapFromColors(const ColorInt *c, int off, int stride, int w, int h, BitmapConfig cfg) {
  Bitmap *b = Bitmap_createBitmap(w, h, cfg); if (!b) return NULL;
  for (int j = 0; j < h; j++) memcpy(b->pixels + (size_t)j * w, c + off + (size_t)j * stride, (size_t)w * 4);
  return b;
}
Bitmap *Bitmap_createScaledBitmap(const Bitmap *s, int w, int h, bool filter) {
  if (!s || s->recycled) return NULL;
  Bitmap *b = Bitmap_createBitmap(w, h, s->config); if (!b) return NULL;
  for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) {
    float fx = (x + .5f) * s->width / w - .5f, fy = (y + .5f) * s->height / h - .5f;
    if (!filter) {
      int ix = (int)((x + .5f) * s->width / w), iy = (int)((y + .5f) * s->height / h);
      if (ix >= s->width) ix = s->width - 1; if (iy >= s->height) iy = s->height - 1;
      b->pixels[(size_t)y * w + x] = s->pixels[(size_t)iy * s->width + ix]; continue;
    }
    int x0 = (int)floorf(fx), y0 = (int)floorf(fy); float tx = fx - x0, ty = fy - y0; uint32_t o = 0;
    for (int sh = 24; sh >= 0; sh -= 8) {
      float v[4]; int xs[2] = {x0, x0 + 1}, ys[2] = {y0, y0 + 1};
      for (int k = 0; k < 4; k++) {
        int cx = xs[k & 1], cy = ys[k >> 1]; cx = cx < 0 ? 0 : cx >= s->width ? s->width - 1 : cx; cy = cy < 0 ? 0 : cy >= s->height ? s->height - 1 : cy;
        v[k] = (float)((s->pixels[(size_t)cy * s->width + cx] >> sh) & 0xFF);
      }
      float r = (v[0] * (1 - tx) + v[1] * tx) * (1 - ty) + (v[2] * (1 - tx) + v[3] * tx) * ty;
      o |= (uint32_t)(r + .5f) << sh;
    }
    b->pixels[(size_t)y * w + x] = o;
  }
  return b;
}
Bitmap *Bitmap_copy(const Bitmap *s, BitmapConfig cfg, bool m) {
  (void)m; if (!s || s->recycled) return NULL;
  Bitmap *b = Bitmap_createBitmap(s->width, s->height, cfg); if (b) memcpy(b->pixels, s->pixels, (size_t)s->width * s->height * 4); return b;
}
int Bitmap_getByteCount(const Bitmap *b) { return b->recycled ? 0 : b->width * b->height * 4; }
void Bitmap_recycle(Bitmap *b) { if (b && !b->recycled) { ap_bmp_bytes -= (size_t)b->width * b->height * 4; free(b->pixels); b->pixels = NULL; b->recycled = true; } }
void Bitmap_destroy(Bitmap *b) { if (!b) return; Bitmap_recycle(b); free(b); }
void Bitmap_eraseColor(Bitmap *b, ColorInt c) { if (b->recycled) return; for (size_t i = 0, n = (size_t)b->width * b->height; i < n; i++) b->pixels[i] = c; }
void Bitmap_getPixels(const Bitmap *b, ColorInt *o, int off, int stride, int x, int y, int w, int h) {
  for (int j = 0; j < h; j++) memcpy(o + off + (size_t)j * stride, b->pixels + (size_t)(y + j) * b->width + x, (size_t)w * 4);
}
void Bitmap_setPixels(Bitmap *b, const ColorInt *p, int off, int stride, int x, int y, int w, int h) {
  for (int j = 0; j < h; j++) memcpy(b->pixels + (size_t)(y + j) * b->width + x, p + off + (size_t)j * stride, (size_t)w * 4);
}
ColorInt Bitmap_getPixel(const Bitmap *b, int x, int y) { return b->pixels[(size_t)y * b->width + x]; }
void Bitmap_setPixel(Bitmap *b, int x, int y, ColorInt c) { b->pixels[(size_t)y * b->width + x] = c; }

typedef struct { uint8_t *d; size_t n, cap; bool fail; } PngBuf;
static void png_sink(void *ctx, void *data, int size) {
  PngBuf *b = ctx; if (b->fail) return;
  if (b->n + (size_t)size > b->cap) {
    size_t nc = b->cap ? b->cap * 2 : 4096; while (nc < b->n + (size_t)size) nc *= 2;
    uint8_t *nd = realloc(b->d, nc); if (!nd) { b->fail = true; return; } b->d = nd; b->cap = nc;
  }
  memcpy(b->d + b->n, data, (size_t)size); b->n += (size_t)size;
}
bool Bitmap_compressPNG(const Bitmap *b, uint8_t **out, size_t *outLen) {
  if (!b || b->recycled) return false;
  size_t n = (size_t)b->width * b->height; uint8_t *rgba = malloc(n * 4); if (!rgba) return false;
  for (size_t i = 0; i < n; i++) { uint32_t c = b->pixels[i]; rgba[i*4] = c >> 16; rgba[i*4+1] = c >> 8; rgba[i*4+2] = c; rgba[i*4+3] = c >> 24; }
  PngBuf pb = {0}; int ok = stbi_write_png_to_func(png_sink, &pb, b->width, b->height, 4, rgba, b->width * 4);
  free(rgba); if (!ok || pb.fail) { free(pb.d); return false; }
  *out = pb.d; *outLen = pb.n; return true;
}
bool Bitmap_compressToFile(const Bitmap *b, BitmapCompressFormat f, int q, const char *path) {
  (void)f; (void)q; uint8_t *d; size_t n; if (!Bitmap_compressPNG(b, &d, &n)) return false;
  FILE *fp = fopen(path, "wb"); if (!fp) { free(d); return false; }
  bool ok = fwrite(d, 1, n, fp) == n; ok &= fclose(fp) == 0; free(d); return ok;
}

/* ---------------- BitmapFactory ---------------- */
void BitmapFactory_Options_init(BitmapFactory_Options *o) { memset(o, 0, sizeof *o); o->inSampleSize = 1; o->inPreferredConfig = Bitmap_Config_ARGB_8888; }
/* PTXC (Tools/tcb_convert_assets.py) -> RGBA 8888 (alfa NAO pre-multiplicado) do tamanho original. Menus/NinePatch/Utility leem os .pac por aqui. */
static stbi_uc *ptxc_expand(const uint8_t *d, int len, int *ow, int *oh) {
#define R16(o) (d[o] | d[(o) + 1] << 8)
  if (len < 28 || d[4] != 1) return NULL;
  int w = R16(6), h = R16(8), x0 = R16(10), y0 = R16(12), cw = R16(14), ch = R16(16), pw = R16(18), n = R16(22);
  if (n < 1 || n > 256 || w < 1 || h < 1 || x0 + cw > w || y0 + ch > h || cw > pw || len < 28 + 4 * n) return NULL;
  uint32_t zl = (uint32_t)d[24 + 4 * n] | (uint32_t)d[25 + 4 * n] << 8 | (uint32_t)d[26 + 4 * n] << 16 | (uint32_t)d[27 + 4 * n] << 24;
  if ((int64_t)zl > (int64_t)len - 28 - 4 * n) return NULL;
  int on = 0; uint8_t *idx = (uint8_t *)stbi_zlib_decode_malloc((const char *)d + 28 + 4 * n, (int)zl, &on);
  if (!idx) return NULL;
  stbi_uc *px = (stbi_uc *)calloc((size_t)w * h, 4);
  if (!px || on < pw * ch) { free(idx); free(px); return NULL; }
  for (int y = 0; y < ch; y++) for (int x = 0; x < cw; x++) {
    const uint8_t *c = d + 24 + 4 * idx[(size_t)y * pw + x]; unsigned a = c[3];     /* clut ABGR LE: bytes R,G,B,A pre-multiplicados */
    stbi_uc *q = px + ((size_t)(y0 + y) * w + x0 + x) * 4;
    if (a) { for (int k = 0; k < 3; k++) { unsigned v = (c[k] * 255u + a / 2) / a; q[k] = (stbi_uc)(v > 255 ? 255 : v); } q[3] = (stbi_uc)a; }
  }
  free(idx); *ow = w; *oh = h; return px;
#undef R16
}
Bitmap *BitmapFactory_decodeByteArray(const uint8_t *data, int off, int len, BitmapFactory_Options *o) {
  if (!data || off < 0 || len <= 0) return NULL;
  int w, h, n; const stbi_uc *p = data + off;
  stbi_uc *px;
  if (len >= 28 && memcmp(p, "PTXC", 4) == 0) {
    px = ptxc_expand(p, len, &w, &h);
    if (!px) { Log_e("BitmapFactory", "PTXC invalido"); return NULL; }
    if (o) { o->outWidth = w; o->outHeight = h; if (o->inJustDecodeBounds) { free(px); return NULL; } }
  } else {
  if (!stbi_info_from_memory(p, len, &w, &h, &n)) { Log_e("BitmapFactory", "formato de imagem nao reconhecido"); return NULL; }
  if (o) { o->outWidth = w; o->outHeight = h; if (o->inJustDecodeBounds) return NULL; }
  px = stbi_load_from_memory(p, len, &w, &h, &n, 4);
  if (!px) { Log_e("BitmapFactory", stbi_failure_reason()); return NULL; }
  }
  int ss = (o && o->inSampleSize > 1) ? o->inSampleSize : 1;
  int ow = (w + ss - 1) / ss, oh = (h + ss - 1) / ss;
#if defined(TCB_INPLACE_BITMAP)      /* experimental: no NDS fez as texturas do demo_08 falharem ("memoria?"); desligado */
  if (ss == 1) {        /* sem reducao: converte RGBA -> ARGB no proprio buffer e o adota (evita ~1 MB transitorio por textura 512x512) */
    Bitmap *ab = calloc(1, sizeof *ab);
    if (ab) {
      uint32_t *pp = (uint32_t *)px; size_t cnt = (size_t)w * h;
      for (size_t k = 0; k < cnt; k++) { const stbi_uc *s = (const stbi_uc *)&pp[k]; pp[k] = Color_argb(s[3], s[0], s[1], s[2]); }
      ab->pixels = pp; ab->width = w; ab->height = h; ab->config = o ? o->inPreferredConfig : Bitmap_Config_ARGB_8888; ap_bmp_bytes += cnt * 4;
      return ab;
    }
  }
#endif
  Bitmap *b = Bitmap_createBitmap(ow, oh, o ? o->inPreferredConfig : Bitmap_Config_ARGB_8888);
  if (b) {
    for (int y = 0; y < oh; y++) for (int x = 0; x < ow; x++) {
      const stbi_uc *s = px + ((size_t)(y * ss) * w + x * ss) * 4;
      b->pixels[(size_t)y * ow + x] = Color_argb(s[3], s[0], s[1], s[2]);
    }
    if (o) { o->outWidth = ow; o->outHeight = oh; }
  }
  stbi_image_free(px); return b;
}
Bitmap *BitmapFactory_decodeStream(FILE *f, BitmapFactory_Options *o) {
  if (!f) return NULL; size_t n; uint8_t *d = Stream_readAll(f, &n); if (!d) return NULL;
  Bitmap *b = BitmapFactory_decodeByteArray(d, 0, (int)n, o); free(d); return b;
}
Bitmap *BitmapFactory_decodeFile(const char *path, BitmapFactory_Options *o) {
  FILE *f = fopen(path, "rb"); if (!f) { Log_ef("BitmapFactory", "nao abriu %s", path); return NULL; }
  Bitmap *b = BitmapFactory_decodeStream(f, o); fclose(f); return b;
}

/* ---------------- Matrix 2D ---------------- */
void Matrix_reset(Matrix *m) { static const float I[9] = {1,0,0, 0,1,0, 0,0,1}; memcpy(m->m, I, sizeof I); }
static void mul3(Matrix *out, const Matrix *a, const Matrix *b) {      /* out = a * b */
  float r[9]; for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) r[i*3+j] = a->m[i*3]*b->m[j] + a->m[i*3+1]*b->m[3+j] + a->m[i*3+2]*b->m[6+j];
  memcpy(out->m, r, sizeof r);
}
void Matrix_postConcat(Matrix *m, const Matrix *o) { mul3(m, o, m); }
void Matrix_preConcat(Matrix *m, const Matrix *o) { mul3(m, m, o); }
static Matrix scale_m(float sx, float sy) { Matrix s; Matrix_reset(&s); s.m[0] = sx; s.m[4] = sy; return s; }
static Matrix trans_m(float dx, float dy) { Matrix t; Matrix_reset(&t); t.m[2] = dx; t.m[5] = dy; return t; }
void Matrix_postScale(Matrix *m, float sx, float sy) { Matrix s = scale_m(sx, sy); mul3(m, &s, m); }
void Matrix_postTranslate(Matrix *m, float dx, float dy) { Matrix t = trans_m(dx, dy); mul3(m, &t, m); }
void Matrix_preTranslate(Matrix *m, float dx, float dy) { Matrix t = trans_m(dx, dy); mul3(m, m, &t); }
void Matrix_preScale(Matrix *m, float sx, float sy) { Matrix s = scale_m(sx, sy); mul3(m, m, &s); }
void Matrix_preRotate(Matrix *m, float deg) {
  float a = deg * 0.017453292f, c = cosf(a), s = sinf(a); Matrix r; Matrix_reset(&r);
  r.m[0] = c; r.m[1] = -s; r.m[3] = s; r.m[4] = c; mul3(m, m, &r);
}
void Matrix_mapPoint(const Matrix *m, float *x, float *y) {
  float nx = m->m[0] * *x + m->m[1] * *y + m->m[2], ny = m->m[3] * *x + m->m[4] * *y + m->m[5]; *x = nx; *y = ny;
}
bool Matrix_invert(const Matrix *m, Matrix *inv) {
  float a = m->m[0], b = m->m[1], c = m->m[2], d = m->m[3], e = m->m[4], f = m->m[5], det = a * e - b * d;
  if (fabsf(det) < 1e-12f) return false;
  float id = 1.f / det; Matrix_reset(inv);
  inv->m[0] = e * id; inv->m[1] = -b * id; inv->m[2] = (b * f - c * e) * id;
  inv->m[3] = -d * id; inv->m[4] = a * id; inv->m[5] = (c * d - a * f) * id; return true;
}

/* ---------------- android.opengl.Matrix ---------------- */
void GLMatrix_setIdentityM(float *m, int o) { for (int i = 0; i < 16; i++) m[o + i] = 0; for (int i = 0; i < 16; i += 5) m[o + i] = 1.f; }
void GLMatrix_multiplyMM(float *r, int ro, const float *l, int lo, const float *rh, int rho) {
  float t[16];
  for (int i = 0; i < 4; i++) {
    float r0 = rh[rho+i*4], r1 = rh[rho+i*4+1], r2 = rh[rho+i*4+2], r3 = rh[rho+i*4+3];
    for (int j = 0; j < 4; j++) t[i*4+j] = l[lo+j]*r0 + l[lo+4+j]*r1 + l[lo+8+j]*r2 + l[lo+12+j]*r3;
  }
  memcpy(r + ro, t, sizeof t);
}
void GLMatrix_multiplyMV(float *rv, int ro, const float *m, int mo, const float *v, int vo) {
  float x = v[vo], y = v[vo+1], z = v[vo+2], w = v[vo+3];
  for (int i = 0; i < 4; i++) rv[ro+i] = m[mo+i]*x + m[mo+4+i]*y + m[mo+8+i]*z + m[mo+12+i]*w;
}
void GLMatrix_translateM(float *m, int o, float x, float y, float z) { for (int i = 0; i < 4; i++) m[o+12+i] += m[o+i]*x + m[o+4+i]*y + m[o+8+i]*z; }
void GLMatrix_scaleM(float *m, int o, float x, float y, float z) { for (int i = 0; i < 4; i++) { m[o+i] *= x; m[o+4+i] *= y; m[o+8+i] *= z; } }
void GLMatrix_rotateM(float *m, int o, float a, float x, float y, float z) {
  float rm[16], t[16]; a *= 0.017453292f; float s = sinf(a), c = cosf(a), len = sqrtf(x*x + y*y + z*z);
  if (len == 0) return; if (len != 1) { x /= len; y /= len; z /= len; }
  float nc = 1 - c, xy = x*y, yz = y*z, zx = z*x, xs = x*s, ys = y*s, zs = z*s;
  rm[0] = x*x*nc + c;  rm[4] = xy*nc - zs;  rm[8]  = zx*nc + ys; rm[12] = 0;
  rm[1] = xy*nc + zs;  rm[5] = y*y*nc + c;  rm[9]  = yz*nc - xs; rm[13] = 0;
  rm[2] = zx*nc - ys;  rm[6] = yz*nc + xs;  rm[10] = z*z*nc + c;  rm[14] = 0;
  rm[3] = rm[7] = rm[11] = 0; rm[15] = 1;
  GLMatrix_multiplyMM(t, 0, m, o, rm, 0); memcpy(m + o, t, sizeof t);
}
void GLMatrix_orthoM(float *m, int o, float l, float r, float b, float t, float n, float f) {
  float rw = 1.f / (r - l), rh = 1.f / (t - b), rd = 1.f / (f - n);
  for (int i = 0; i < 16; i++) m[o+i] = 0;
  m[o+0] = 2*rw; m[o+5] = 2*rh; m[o+10] = -2*rd; m[o+12] = -(r+l)*rw; m[o+13] = -(t+b)*rh; m[o+14] = -(f+n)*rd; m[o+15] = 1;
}
void GLMatrix_frustumM(float *m, int o, float l, float r, float b, float t, float n, float f) {
  float rw = 1.f/(r-l), rh = 1.f/(t-b), rd = 1.f/(f-n);
  for (int i = 0; i < 16; i++) m[o+i] = 0;
  m[o+0] = 2*n*rw; m[o+5] = 2*n*rh; m[o+8] = (r+l)*rw; m[o+9] = (t+b)*rh; m[o+10] = -(f+n)*rd; m[o+11] = -1; m[o+14] = -2*f*n*rd;
}
bool GLMatrix_invertM(float *inv, int io, const float *mm, int mo) {
  const float *m = mm + mo; float d[16], det;
  d[0]  =  m[5]*m[10]*m[15] - m[5]*m[11]*m[14] - m[9]*m[6]*m[15] + m[9]*m[7]*m[14] + m[13]*m[6]*m[11] - m[13]*m[7]*m[10];
  d[4]  = -m[4]*m[10]*m[15] + m[4]*m[11]*m[14] + m[8]*m[6]*m[15] - m[8]*m[7]*m[14] - m[12]*m[6]*m[11] + m[12]*m[7]*m[10];
  d[8]  =  m[4]*m[9]*m[15]  - m[4]*m[11]*m[13] - m[8]*m[5]*m[15] + m[8]*m[7]*m[13] + m[12]*m[5]*m[11] - m[12]*m[7]*m[9];
  d[12] = -m[4]*m[9]*m[14]  + m[4]*m[10]*m[13] + m[8]*m[5]*m[14] - m[8]*m[6]*m[13] - m[12]*m[5]*m[10] + m[12]*m[6]*m[9];
  d[1]  = -m[1]*m[10]*m[15] + m[1]*m[11]*m[14] + m[9]*m[2]*m[15] - m[9]*m[3]*m[14] - m[13]*m[2]*m[11] + m[13]*m[3]*m[10];
  d[5]  =  m[0]*m[10]*m[15] - m[0]*m[11]*m[14] - m[8]*m[2]*m[15] + m[8]*m[3]*m[14] + m[12]*m[2]*m[11] - m[12]*m[3]*m[10];
  d[9]  = -m[0]*m[9]*m[15]  + m[0]*m[11]*m[13] + m[8]*m[1]*m[15] - m[8]*m[3]*m[13] - m[12]*m[1]*m[11] + m[12]*m[3]*m[9];
  d[13] =  m[0]*m[9]*m[14]  - m[0]*m[10]*m[13] - m[8]*m[1]*m[14] + m[8]*m[2]*m[13] + m[12]*m[1]*m[10] - m[12]*m[2]*m[9];
  d[2]  =  m[1]*m[6]*m[15]  - m[1]*m[7]*m[14]  - m[5]*m[2]*m[15] + m[5]*m[3]*m[14] + m[13]*m[2]*m[7]  - m[13]*m[3]*m[6];
  d[6]  = -m[0]*m[6]*m[15]  + m[0]*m[7]*m[14]  + m[4]*m[2]*m[15] - m[4]*m[3]*m[14] - m[12]*m[2]*m[7]  + m[12]*m[3]*m[6];
  d[10] =  m[0]*m[5]*m[15]  - m[0]*m[7]*m[13]  - m[4]*m[1]*m[15] + m[4]*m[3]*m[13] + m[12]*m[1]*m[7]  - m[12]*m[3]*m[5];
  d[14] = -m[0]*m[5]*m[14]  + m[0]*m[6]*m[13]  + m[4]*m[1]*m[14] - m[4]*m[2]*m[13] - m[12]*m[1]*m[6]  + m[12]*m[2]*m[5];
  d[3]  = -m[1]*m[6]*m[11]  + m[1]*m[7]*m[10]  + m[5]*m[2]*m[11] - m[5]*m[3]*m[10] - m[9]*m[2]*m[7]   + m[9]*m[3]*m[6];
  d[7]  =  m[0]*m[6]*m[11]  - m[0]*m[7]*m[10]  - m[4]*m[2]*m[11] + m[4]*m[3]*m[10] + m[8]*m[2]*m[7]   - m[8]*m[3]*m[6];
  d[11] = -m[0]*m[5]*m[11]  + m[0]*m[7]*m[9]   + m[4]*m[1]*m[11] - m[4]*m[3]*m[9]  - m[8]*m[1]*m[7]   + m[8]*m[3]*m[5];
  d[15] =  m[0]*m[5]*m[10]  - m[0]*m[6]*m[9]   - m[4]*m[1]*m[10] + m[4]*m[2]*m[9]  + m[8]*m[1]*m[6]   - m[8]*m[2]*m[5];
  det = m[0]*d[0] + m[1]*d[4] + m[2]*d[8] + m[3]*d[12];
  if (det == 0.f) return false;
  det = 1.f / det; for (int i = 0; i < 16; i++) inv[io + i] = d[i] * det; return true;
}
