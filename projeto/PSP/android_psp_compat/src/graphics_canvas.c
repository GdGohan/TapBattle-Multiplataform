/* Typeface, Paint, ColorFilter, Shader, Path e Canvas (rasterizador por software, sem AA nas formas;
 * texto TTF com AA via stb_truetype; fonte 8x8 embutida como fallback). */
#include "android_psp.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "stb_truetype.h"
#include "font8x8_basic.h"
#include "font8x8_ext_latin.h"

#define AP_MIN(a,b) ((a)<(b)?(a):(b))
#define AP_MAX(a,b) ((a)>(b)?(a):(b))
static inline int clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
static inline uint8_t clamp8f(float v) { return v <= 0 ? 0 : v >= 255 ? 255 : (uint8_t)(v + .5f); }

/* ======================= Typeface ======================= */
struct Typeface { stbtt_fontinfo info; uint8_t *data; bool valid; int style; };
static Typeface t_def, t_bold = { .style = Typeface_BOLD }, t_mono;
Typeface *const Typeface_DEFAULT = &t_def, *const Typeface_DEFAULT_BOLD = &t_bold, *const Typeface_MONOSPACE = &t_mono;
Typeface *Typeface_create(Typeface *family, int style) {
  Typeface *t = calloc(1, sizeof *t); if (!t) return family;
  if (family) *t = *family;
  t->style = style; return t;                    /* compartilha 'data' com a familia (nunca liberado) */
}
Typeface *Typeface_createFromFile(const char *path) {
  FILE *f = fopen(path, "rb"); if (!f) return NULL;
  size_t n; uint8_t *d = Stream_readAll(f, &n); fclose(f); if (!d) return NULL;
  Typeface *t = calloc(1, sizeof *t);
  if (!t || !stbtt_InitFont(&t->info, d, stbtt_GetFontOffsetForIndex(d, 0))) { free(d); free(t); Log_ef("Typeface", "fonte invalida: %s", path); return NULL; }
  t->data = d; t->valid = true; return t;
}

/* Fonte padrao do "sistema": no Android e a fonte do aparelho (com japones). Aqui carrega
 * <dir>/font.ttf|.ttc|.otf (ou <dir>/assets/...) para DEFAULT, DEFAULT_BOLD e MONOSPACE.
 * Chamar ANTES de criar Typefaces derivadas (Typeface_create copia a familia). */
bool Typeface_loadDefaultFrom(const char *dir) {
#ifdef TCB_NDS_NOFONT
  (void)dir; Log_wf("Typeface", "NDS: font.ttf (1,7 MB lidos de uma vez) nao carregada; texto fora do latim sai como ?"); return false;   /* heap util do DSi ~13 MB */
#endif
  static const char *names[] = { "font.ttf", "font.ttc", "font.otf", "assets/font.ttf", "assets/font.ttc", "assets/font.otf" };
  char p[600];
  for (unsigned i = 0; i < sizeof names / sizeof names[0]; i++) {
    snprintf(p, sizeof p, "%s/%s", dir ? dir : ".", names[i]);
    Typeface *t = Typeface_createFromFile(p);
    if (!t) continue;
    t_def.info = t->info; t_def.data = t->data; t_def.valid = true;
    t_bold.info = t->info; t_bold.data = t->data; t_bold.valid = true;
    if (!t_mono.valid) { t_mono.info = t->info; t_mono.data = t->data; t_mono.valid = true; }
    free(t);
    Log_if("Typeface", "fonte padrao: %s", p);
    return true;
  }
  Log_wf("Typeface", "sem %s/font.ttf: texto nao-latino (japones) sai como '?'", dir ? dir : ".");
  return false;
}

/* ======================= UTF-8 ======================= */
static uint32_t utf8_next(const char **ps) {
  const uint8_t *s = (const uint8_t *)*ps; uint32_t c = *s++;
  if (c < 0x80) {} else if ((c >> 5) == 6 && (s[0] >> 6) == 2) { c = (c & 31) << 6 | (s[0] & 63); s++; }
  else if ((c >> 4) == 14 && (s[0] >> 6) == 2 && (s[1] >> 6) == 2) { c = (c & 15) << 12 | (s[0] & 63) << 6 | (s[1] & 63); s += 2; }
  else if ((c >> 3) == 30 && (s[0] >> 6) == 2 && (s[1] >> 6) == 2 && (s[2] >> 6) == 2) { c = (c & 7) << 18 | (s[0] & 63) << 12 | (s[1] & 63) << 6 | (s[2] & 63); s += 3; }
  else c = '?';
  *ps = (const char *)s; return c;
}

/* ======================= ColorFilter / Shader ======================= */
struct ColorFilter { int type; float mat[20]; ColorInt a, b; PorterDuffMode mode; };
ColorFilter *ColorMatrixColorFilter_new(const float m[20]) { ColorFilter *f = calloc(1, sizeof *f); if (f) { f->type = 1; memcpy(f->mat, m, sizeof f->mat); } return f; }
ColorFilter *LightingColorFilter_new(ColorInt mul, ColorInt add) { ColorFilter *f = calloc(1, sizeof *f); if (f) { f->type = 2; f->a = mul; f->b = add; } return f; }
ColorFilter *PorterDuffColorFilter_new(ColorInt c, PorterDuffMode m) { ColorFilter *f = calloc(1, sizeof *f); if (f) { f->type = 3; f->a = c; f->mode = m; } return f; }
void ColorFilter_free(ColorFilter *f) { free(f); }

#define SHADER_MAX 8
struct Shader { bool radial; float x0, y0, x1, y1, r; int n; ColorInt c[SHADER_MAX]; float pos[SHADER_MAX]; };
static Shader *shader_new(const ColorInt *colors, const float *pos, int n) {
  if (n < 2) return NULL; if (n > SHADER_MAX) n = SHADER_MAX;
  Shader *s = calloc(1, sizeof *s); if (!s) return NULL; s->n = n;
  for (int i = 0; i < n; i++) { s->c[i] = colors[i]; s->pos[i] = pos ? pos[i] : (float)i / (n - 1); }
  return s;
}
Shader *LinearGradient_new(float x0, float y0, float x1, float y1, const ColorInt *c, const float *pos, int n) {
  Shader *s = shader_new(c, pos, n); if (s) { s->x0 = x0; s->y0 = y0; s->x1 = x1; s->y1 = y1; } return s;
}
Shader *RadialGradient_new(float cx, float cy, float r, const ColorInt *c, const float *pos, int n) {
  Shader *s = shader_new(c, pos, n); if (s) { s->radial = true; s->x0 = cx; s->y0 = cy; s->r = r; } return s;
}
void Shader_free(Shader *s) { free(s); }
static ColorInt shader_at(const Shader *s, float x, float y) {      /* x,y em coords locais; CLAMP */
  float t;
  if (s->radial) t = s->r > 0 ? sqrtf((x - s->x0) * (x - s->x0) + (y - s->y0) * (y - s->y0)) / s->r : 0;
  else { float dx = s->x1 - s->x0, dy = s->y1 - s->y0, d2 = dx * dx + dy * dy; t = d2 > 0 ? ((x - s->x0) * dx + (y - s->y0) * dy) / d2 : 0; }
  t = t < 0 ? 0 : t > 1 ? 1 : t;
  if (t <= s->pos[0]) return s->c[0];
  for (int i = 1; i < s->n; i++) if (t <= s->pos[i]) {
    float span = s->pos[i] - s->pos[i-1], u = span > 0 ? (t - s->pos[i-1]) / span : 1; uint32_t o = 0;
    for (int sh = 24; sh >= 0; sh -= 8) { float a = (s->c[i-1] >> sh) & 0xFF, b = (s->c[i] >> sh) & 0xFF; o |= (uint32_t)clamp8f(a + (b - a) * u) << sh; }
    return o;
  }
  return s->c[s->n - 1];
}

/* ======================= Blend (straight alpha) ======================= */
static ColorInt blend_pd(ColorInt src, ColorInt dst, PorterDuffMode m) {
  float sa = Color_alpha(src) / 255.f, da = Color_alpha(dst) / 255.f;
  float sc[3] = { Color_red(src) / 255.f, Color_green(src) / 255.f, Color_blue(src) / 255.f };
  float dc[3] = { Color_red(dst) / 255.f, Color_green(dst) / 255.f, Color_blue(dst) / 255.f };
  float ra, rc[3];
  float sp[3] = { sc[0]*sa, sc[1]*sa, sc[2]*sa }, dp[3] = { dc[0]*da, dc[1]*da, dc[2]*da };   /* pre-multiplicados */
  float fs = 1, fd = 0;
  switch (m) {
    case PorterDuff_CLEAR: fs = 0; fd = 0; break;     case PorterDuff_SRC: fs = 1; fd = 0; break;
    case PorterDuff_DST: fs = 0; fd = 1; break;       case PorterDuff_SRC_OVER: fs = 1; fd = 1 - sa; break;
    case PorterDuff_DST_OVER: fs = 1 - da; fd = 1; break; case PorterDuff_SRC_IN: fs = da; fd = 0; break;
    case PorterDuff_DST_IN: fs = 0; fd = sa; break;   case PorterDuff_SRC_OUT: fs = 1 - da; fd = 0; break;
    case PorterDuff_DST_OUT: fs = 0; fd = 1 - sa; break; case PorterDuff_SRC_ATOP: fs = da; fd = 1 - sa; break;
    case PorterDuff_DST_ATOP: fs = 1 - da; fd = sa; break; case PorterDuff_XOR: fs = 1 - da; fd = 1 - sa; break;
    case PorterDuff_ADD: fs = 1; fd = 1; break;
    default: break;
  }
  if (m == PorterDuff_MULTIPLY || m == PorterDuff_SCREEN || m == PorterDuff_DARKEN || m == PorterDuff_LIGHTEN) {
    ra = sa + da - sa * da;
    for (int i = 0; i < 3; i++) {
      float s = sp[i], d = dp[i];
      switch (m) {
        case PorterDuff_MULTIPLY: rc[i] = s * (1 - da) + d * (1 - sa) + s * d; break;
        case PorterDuff_SCREEN:   rc[i] = s + d - s * d; break;
        case PorterDuff_DARKEN:   rc[i] = s + d - fmaxf(s * da, d * sa); break;
        default:                  rc[i] = s + d - fminf(s * da, d * sa); break;
      }
    }
  } else {
    ra = sa * fs + da * fd; for (int i = 0; i < 3; i++) rc[i] = sp[i] * fs + dp[i] * fd;
  }
  if (ra > 1) ra = 1; if (ra <= 0) return 0;
  return Color_argb(clamp8f(ra * 255), clamp8f(rc[0] / ra * 255), clamp8f(rc[1] / ra * 255), clamp8f(rc[2] / ra * 255));
}
static inline ColorInt over(ColorInt s, ColorInt d) {            /* SRC_OVER em inteiros (caminho quente) */
  uint32_t sa = s >> 24; if (sa == 255) return s; if (sa == 0) return d;
  uint32_t da = d >> 24;
  if (da == 255) {
    uint32_t ia = 255 - sa;
    uint32_t r = (((s >> 16) & 255) * sa + ((d >> 16) & 255) * ia + 127) / 255, g = (((s >> 8) & 255) * sa + ((d >> 8) & 255) * ia + 127) / 255,
             b = ((s & 255) * sa + (d & 255) * ia + 127) / 255;
    return 0xFF000000u | r << 16 | g << 8 | b;
  }
  return blend_pd(s, d, PorterDuff_SRC_OVER);
}
static ColorInt apply_filter(const ColorFilter *f, ColorInt c) {
  if (!f) return c;
  if (f->type == 1) {
    float r = Color_red(c), g = Color_green(c), b = Color_blue(c), a = Color_alpha(c); const float *m = f->mat;
    return Color_argb(clamp8f(m[15]*r + m[16]*g + m[17]*b + m[18]*a + m[19]), clamp8f(m[0]*r + m[1]*g + m[2]*b + m[3]*a + m[4]),
                      clamp8f(m[5]*r + m[6]*g + m[7]*b + m[8]*a + m[9]), clamp8f(m[10]*r + m[11]*g + m[12]*b + m[13]*a + m[14]));
  }
  if (f->type == 2) {
    int r = Color_red(c) * Color_red(f->a) / 255 + Color_red(f->b), g = Color_green(c) * Color_green(f->a) / 255 + Color_green(f->b),
        b = Color_blue(c) * Color_blue(f->a) / 255 + Color_blue(f->b);
    return Color_argb(Color_alpha(c), clampi(r, 0, 255), clampi(g, 0, 255), clampi(b, 0, 255));
  }
  return blend_pd(f->a, c, f->mode);
}
static inline void put_px(uint32_t *dst, ColorInt src, const Paint *p) {
  if (p && p->useXfermode) *dst = blend_pd(src, *dst, p->xfermode); else *dst = over(src, *dst);
}

/* ======================= Paint ======================= */
void Paint_init(Paint *p, int flags) {
  memset(p, 0, sizeof *p); p->color = Color_BLACK; p->style = Paint_Style_FILL; p->textSize = 12.f; p->flags = flags; p->join = Paint_Join_MITER; p->typeface = Typeface_DEFAULT;
}
Paint *Paint_new(int flags) { Paint *p = (Paint *)calloc(1, sizeof(Paint)); if (p) Paint_init(p, flags); return p; }
void Paint_setColor(Paint *p, ColorInt c) { p->color = c; }
void Paint_setARGB(Paint *p, int a, int r, int g, int b) { p->color = Color_argb(a, r, g, b); }
void Paint_setAlpha(Paint *p, int a) { p->color = (p->color & 0x00FFFFFFu) | ((uint32_t)clampi(a, 0, 255) << 24); }
void Paint_setStyle(Paint *p, PaintStyle s) { p->style = s; }
void Paint_setStrokeWidth(Paint *p, float w) { p->strokeWidth = w; }
void Paint_setStrokeJoin(Paint *p, PaintJoin j) { p->join = j; }
void Paint_setTextSize(Paint *p, float s) { p->textSize = s; }
float Paint_getTextSize(const Paint *p) { return p->textSize; }
void Paint_setTextAlign(Paint *p, PaintAlign a) { p->align = a; }
void Paint_setTypeface(Paint *p, Typeface *t) { p->typeface = t ? t : Typeface_DEFAULT; }
void Paint_setFakeBoldText(Paint *p, bool b) { p->fakeBold = b; }
void Paint_setAntiAlias(Paint *p, bool b) { if (b) p->flags |= Paint_ANTI_ALIAS_FLAG; else p->flags &= ~Paint_ANTI_ALIAS_FLAG; }
void Paint_setFilterBitmap(Paint *p, bool b) { if (b) p->flags |= Paint_FILTER_BITMAP_FLAG; else p->flags &= ~Paint_FILTER_BITMAP_FLAG; }
void Paint_setColorFilter(Paint *p, ColorFilter *f) { p->colorFilter = f; }
void Paint_setShader(Paint *p, Shader *s) { p->shader = s; }
void Paint_setXfermode(Paint *p, void *en, void *m) { p->useXfermode = (en != NULL); p->xfermode = (PorterDuffMode)(intptr_t)m; }

/* --- metricas / fonte --- */
static bool tt_ok(const Paint *p) { return p->typeface && p->typeface->valid; }
static float glyph_advance(const Paint *p, uint32_t cp) {
  if (tt_ok(p)) {
    float sc = stbtt_ScaleForPixelHeight(&p->typeface->info, p->textSize); int adv, lsb;
    stbtt_GetCodepointHMetrics(&p->typeface->info, (int)cp, &adv, &lsb); return adv * sc;
  }
  return p->textSize * (p->typeface == Typeface_MONOSPACE ? 0.6f : 0.55f);     /* fonte 8x8: largura fixa */
}
float Paint_measureText(const Paint *p, const char *s) { float w = 0; while (s && *s) w += glyph_advance(p, utf8_next(&s)); return w; }
int Paint_getTextWidths(const Paint *p, const char *s, float *w) { int n = 0; while (s && *s) { float a = glyph_advance(p, utf8_next(&s)); if (w) w[n] = a; n++; } return n; }
float Paint_getFontMetrics(const Paint *p, Paint_FontMetrics *fm) {
  float asc, desc, gap = 0;
  if (tt_ok(p)) {
    int a, d, g; stbtt_GetFontVMetrics(&p->typeface->info, &a, &d, &g); float sc = stbtt_ScaleForPixelHeight(&p->typeface->info, p->textSize);
    asc = -a * sc; desc = -d * sc; gap = g * sc;
  } else { asc = -0.8f * p->textSize; desc = 0.2f * p->textSize; }
  if (fm) { fm->ascent = asc; fm->descent = desc; fm->top = asc * 1.1f; fm->bottom = desc * 1.2f; fm->leading = gap; }
  return desc - asc + gap;
}

/* ======================= Path ======================= */
struct Path { float *pt; int n, cap; int *start; int ns, scap; bool *closed; };
Path *Path_new(void) { return calloc(1, sizeof(Path)); }
void Path_free(Path *p) { if (p) { free(p->pt); free(p->start); free(p->closed); free(p); } }
void Path_reset(Path *p) { p->n = 0; p->ns = 0; }
static void path_add(Path *p, float x, float y) {
  if (p->n == p->cap) { p->cap = p->cap ? p->cap * 2 : 32; p->pt = realloc(p->pt, p->cap * 2 * sizeof(float)); }
  p->pt[p->n * 2] = x; p->pt[p->n * 2 + 1] = y; p->n++;
}
void Path_moveTo(Path *p, float x, float y) {
  if (p->ns == p->scap) { p->scap = p->scap ? p->scap * 2 : 8; p->start = realloc(p->start, p->scap * sizeof(int)); p->closed = realloc(p->closed, p->scap * sizeof(bool)); }
  p->start[p->ns] = p->n; p->closed[p->ns] = false; p->ns++; path_add(p, x, y);
}
void Path_lineTo(Path *p, float x, float y) { if (p->ns == 0) Path_moveTo(p, x, y); else path_add(p, x, y); }
void Path_close(Path *p) { if (p->ns) p->closed[p->ns - 1] = true; }

/* ======================= Canvas ======================= */
#define STACK_MAX 32
typedef struct { Matrix m; int cl, ct, cr, cb; } CState;
struct Canvas { Bitmap *bmp; CState st[STACK_MAX]; int sp; };

Canvas *Canvas_new(Bitmap *t) {
  if (!t || t->recycled) return NULL; Canvas *c = calloc(1, sizeof *c); if (!c) return NULL;
  c->bmp = t; Matrix_reset(&c->st[0].m); c->st[0].cl = c->st[0].ct = 0; c->st[0].cr = t->width; c->st[0].cb = t->height; return c;
}
void Canvas_free(Canvas *c) { free(c); }
int Canvas_getWidth(const Canvas *c) { return c->bmp->width; }
int Canvas_getHeight(const Canvas *c) { return c->bmp->height; }
static CState *S(Canvas *c) { return &c->st[c->sp]; }
int Canvas_save(Canvas *c) { if (c->sp + 1 >= STACK_MAX) { Log_e("Canvas", "save(): pilha cheia"); return c->sp; } c->st[c->sp + 1] = c->st[c->sp]; return ++c->sp; }
int Canvas_saveLayer(Canvas *c, float l, float t, float r, float b, const Paint *p) { (void)l; (void)t; (void)r; (void)b; (void)p; return Canvas_save(c); }
void Canvas_restore(Canvas *c) { if (c->sp > 0) c->sp--; }
void Canvas_translate(Canvas *c, float dx, float dy) { Matrix_preTranslate(&S(c)->m, dx, dy); }
void Canvas_scale(Canvas *c, float sx, float sy) { Matrix_preScale(&S(c)->m, sx, sy); }
void Canvas_rotate(Canvas *c, float d) { Matrix_preRotate(&S(c)->m, d); }
void Canvas_clipRect(Canvas *c, float l, float t, float r, float b) {
  CState *s = S(c); float xs[4] = {l, r, r, l}, ys[4] = {t, t, b, b}, mnx = 1e30f, mny = 1e30f, mxx = -1e30f, mxy = -1e30f;
  for (int i = 0; i < 4; i++) { Matrix_mapPoint(&s->m, &xs[i], &ys[i]); mnx = fminf(mnx, xs[i]); mxx = fmaxf(mxx, xs[i]); mny = fminf(mny, ys[i]); mxy = fmaxf(mxy, ys[i]); }
  s->cl = AP_MAX(s->cl, (int)floorf(mnx + .5f)); s->ct = AP_MAX(s->ct, (int)floorf(mny + .5f));
  s->cr = AP_MIN(s->cr, (int)floorf(mxx + .5f)); s->cb = AP_MIN(s->cb, (int)floorf(mxy + .5f));
}
static bool axis_aligned(const Matrix *m) { return fabsf(m->m[1]) < 1e-6f && fabsf(m->m[3]) < 1e-6f; }
static float mat_scale(const Matrix *m) { return sqrtf(fabsf(m->m[0] * m->m[4] - m->m[1] * m->m[3])); }

/* cor da fonte para o pixel (x,y) de dispositivo, aplicando shader, alfa e filtro */
typedef struct { const Paint *p; Matrix inv; bool useShader; } Src;
static void src_init(Src *s, const Paint *p, const Matrix *ctm) {
  s->p = p; s->useShader = p->shader && Matrix_invert(ctm, &s->inv);
}
static inline ColorInt src_color(const Src *s, int x, int y) {
  ColorInt c = s->p->color;
  if (s->useShader) {
    float fx = x + .5f, fy = y + .5f; Matrix_mapPoint(&s->inv, &fx, &fy);
    ColorInt g = shader_at(s->p->shader, fx, fy); int a = Color_alpha(g) * Color_alpha(c) / 255; c = (g & 0x00FFFFFFu) | (uint32_t)a << 24;
  }
  return apply_filter(s->p->colorFilter, c);
}
/* preenche [x0,x1) na linha y com a cor da fonte */
static void fill_span(Canvas *c, int y, int x0, int x1, const Src *s) {
  CState *st = S(c); if (y < st->ct || y >= st->cb) return;
  x0 = AP_MAX(x0, st->cl); x1 = AP_MIN(x1, st->cr); if (x0 >= x1) return;
  uint32_t *row = c->bmp->pixels + (size_t)y * c->bmp->width;
  if (!s->useShader) { ColorInt col = src_color(s, x0, y); for (int x = x0; x < x1; x++) put_px(&row[x], col, s->p); }
  else for (int x = x0; x < x1; x++) put_px(&row[x], src_color(s, x, y), s->p);
}

/* ---- mascara de cobertura (une varios poligonos sem dupla composicao) ---- */
typedef struct { int x0, y0, w, h; uint8_t *d; } Mask;
static bool mask_init(Mask *m, Canvas *c, float minx, float miny, float maxx, float maxy) {
  CState *st = S(c);
  m->x0 = AP_MAX(st->cl, (int)floorf(minx)); m->y0 = AP_MAX(st->ct, (int)floorf(miny));
  int x1 = AP_MIN(st->cr, (int)ceilf(maxx) + 1), y1 = AP_MIN(st->cb, (int)ceilf(maxy) + 1);
  m->w = x1 - m->x0; m->h = y1 - m->y0; m->d = NULL; if (m->w <= 0 || m->h <= 0) return false;
  m->d = calloc((size_t)m->w * m->h, 1); return m->d != NULL;
}
static int cmpf(const void *a, const void *b) { float x = *(const float *)a, y = *(const float *)b; return x < y ? -1 : x > y; }
static void mask_poly(Mask *m, const float *p, int n) {          /* par-impar, amostra no centro do pixel */
  if (n < 3) return; float mny = 1e30f, mxy = -1e30f;
  for (int i = 0; i < n; i++) { mny = fminf(mny, p[i*2+1]); mxy = fmaxf(mxy, p[i*2+1]); }
  float *xs = malloc((size_t)n * sizeof(float)); if (!xs) return;
  int ys = AP_MAX(m->y0, (int)ceilf(mny - .5f)), ye = AP_MIN(m->y0 + m->h - 1, (int)floorf(mxy - .5f));
  for (int y = ys; y <= ye; y++) {
    float cy = y + .5f; int k = 0;
    for (int i = 0, j = n - 1; i < n; j = i++) {
      float ay = p[j*2+1], by = p[i*2+1]; if ((ay <= cy) == (by <= cy)) continue;
      xs[k++] = p[j*2] + (cy - ay) / (by - ay) * (p[i*2] - p[j*2]);
    }
    qsort(xs, k, sizeof(float), cmpf);
    for (int i = 0; i + 1 < k; i += 2) {
      int xa = AP_MAX(m->x0, (int)ceilf(xs[i] - .5f)), xb = AP_MIN(m->x0 + m->w, (int)ceilf(xs[i+1] - .5f));
      if (xa < xb) memset(m->d + (size_t)(y - m->y0) * m->w + (xa - m->x0), 255, (size_t)(xb - xa));
    }
  }
  free(xs);
}
static void mask_flush(Canvas *c, Mask *m, const Src *s) {
  if (!m->d) return;
  for (int j = 0; j < m->h; j++) {
    int y = m->y0 + j, i = 0; const uint8_t *row = m->d + (size_t)j * m->w;
    while (i < m->w) { if (!row[i]) { i++; continue; } int k = i; while (k < m->w && row[k]) k++; fill_span(c, y, m->x0 + i, m->x0 + k, s); i = k; }
  }
  free(m->d); m->d = NULL;
}
static void poly_bounds(const float *p, int n, float *a, float *b, float *cc, float *d) {
  *a = *b = 1e30f; *cc = *d = -1e30f; for (int i = 0; i < n; i++) { *a = fminf(*a, p[i*2]); *cc = fmaxf(*cc, p[i*2]); *b = fminf(*b, p[i*2+1]); *d = fmaxf(*d, p[i*2+1]); }
}
static void to_device(const Matrix *m, float *p, int n) { for (int i = 0; i < n; i++) Matrix_mapPoint(m, &p[i*2], &p[i*2+1]); }

/* contorno: cada segmento vira um quad (largura em px de dispositivo) + juncao */
static void stroke_into(Mask *m, const float *pts, int n, bool closed, float hw, PaintJoin join) {
  int segs = closed ? n : n - 1;
  for (int i = 0; i < segs; i++) {
    float x0 = pts[i*2], y0 = pts[i*2+1], x1 = pts[((i+1)%n)*2], y1 = pts[((i+1)%n)*2+1];
    float dx = x1 - x0, dy = y1 - y0, len = sqrtf(dx * dx + dy * dy); if (len < 1e-6f) continue;
    float ux = dx / len, uy = dy / len, nx = -uy * hw, ny = ux * hw, ex = join == Paint_Join_MITER ? ux * hw : 0, ey = join == Paint_Join_MITER ? uy * hw : 0;
    float q[8] = { x0 - ex + nx, y0 - ey + ny, x1 + ex + nx, y1 + ey + ny, x1 + ex - nx, y1 + ey - ny, x0 - ex - nx, y0 - ey - ny };
    mask_poly(m, q, 4);
  }
  if (join == Paint_Join_ROUND && hw > 0.75f) {
    int vn = closed ? n : n, steps = hw < 4 ? 8 : 16; float cir[64];
    for (int i = 0; i < vn; i++) {
      for (int k = 0; k < steps; k++) { float a = 6.2831853f * k / steps; cir[k*2] = pts[i*2] + cosf(a) * hw; cir[k*2+1] = pts[i*2+1] + sinf(a) * hw; }
      mask_poly(m, cir, steps);
    }
  }
}
static void draw_poly(Canvas *c, const float *devPts, int n, bool closed, const Paint *p) {
  Src s; src_init(&s, p, &S(c)->m);
  float hw = p->strokeWidth * mat_scale(&S(c)->m) * .5f; if (hw < .5f) hw = .5f;      /* hairline = 1px */
  float a, b, e, f; poly_bounds(devPts, n, &a, &b, &e, &f);
  bool fill = p->style != Paint_Style_STROKE, stroke = p->style != Paint_Style_FILL;
  float pad = stroke ? hw + 1 : 1; Mask m;
  if (!mask_init(&m, c, a - pad, b - pad, e + pad, f + pad)) return;
  if (fill && closed) mask_poly(&m, devPts, n);
  if (stroke) stroke_into(&m, devPts, n, closed, hw, p->join);
  mask_flush(c, &m, &s);
}

void Canvas_drawColor(Canvas *c, ColorInt color) {
  CState *st = S(c); Paint p; Paint_init(&p, 0); p.color = color; Src s; Matrix id; Matrix_reset(&id); src_init(&s, &p, &id);
  for (int y = st->ct; y < st->cb; y++) fill_span(c, y, st->cl, st->cr, &s);
}
void Canvas_drawRect(Canvas *c, float l, float t, float r, float b, const Paint *p) {
  CState *st = S(c);
  if (p->style == Paint_Style_FILL && axis_aligned(&st->m)) {                      /* caminho rapido */
    float x0 = l, y0 = t, x1 = r, y1 = b; Matrix_mapPoint(&st->m, &x0, &y0); Matrix_mapPoint(&st->m, &x1, &y1);
    if (x0 > x1) { float v = x0; x0 = x1; x1 = v; } if (y0 > y1) { float v = y0; y0 = y1; y1 = v; }
    Src s; src_init(&s, p, &st->m);
    for (int y = (int)ceilf(y0 - .5f); y < (int)ceilf(y1 - .5f); y++) fill_span(c, y, (int)ceilf(x0 - .5f), (int)ceilf(x1 - .5f), &s);
    return;
  }
  float q[8] = { l, t, r, t, r, b, l, b }; to_device(&st->m, q, 4); draw_poly(c, q, 4, true, p);
}
void Canvas_drawRoundRect(Canvas *c, const RectF *r, float rx, float ry, const Paint *p) {
  rx = fminf(rx, RectF_width(r) / 2); ry = fminf(ry, RectF_height(r) / 2);
  if (rx <= 0 || ry <= 0) { Canvas_drawRect(c, r->left, r->top, r->right, r->bottom, p); return; }
  enum { SEG = 8 }; float q[(SEG + 1) * 4 * 2]; int n = 0;
  /* percurso horario (y para baixo): topo-direito, baixo-direito, baixo-esquerdo, topo-esquerdo; cada canto varre +90 graus */
  const float cx[4] = { r->right - rx, r->right - rx, r->left + rx, r->left + rx };
  const float cy[4] = { r->top + ry, r->bottom - ry, r->bottom - ry, r->top + ry };
  const float start[4] = { 270, 0, 90, 180 };
  for (int k = 0; k < 4; k++) for (int i = 0; i <= SEG; i++) {
    float a = (start[k] + 90.f * i / SEG) * 0.017453292f;
    q[n*2] = cx[k] + cosf(a) * rx; q[n*2+1] = cy[k] + sinf(a) * ry; n++;
  }
  to_device(&S(c)->m, q, n); draw_poly(c, q, n, true, p);
}
void Canvas_drawCircle(Canvas *c, float cx, float cy, float radius, const Paint *p) {
  int n = clampi((int)(radius * mat_scale(&S(c)->m) * 1.2f) + 8, 12, 64); float q[128];
  for (int i = 0; i < n; i++) { float a = 6.2831853f * i / n; q[i*2] = cx + cosf(a) * radius; q[i*2+1] = cy + sinf(a) * radius; }
  to_device(&S(c)->m, q, n); draw_poly(c, q, n, true, p);
}
void Canvas_drawLine(Canvas *c, float x0, float y0, float x1, float y1, const Paint *p) {
  float q[4] = { x0, y0, x1, y1 }; to_device(&S(c)->m, q, 2);
  Paint lp = *p; lp.style = Paint_Style_STROKE; if (lp.join == Paint_Join_MITER) lp.join = Paint_Join_BEVEL; draw_poly(c, q, 2, false, &lp);
}
void Canvas_drawPath(Canvas *c, const Path *path, const Paint *p) {
  for (int s = 0; s < path->ns; s++) {
    int a = path->start[s], b = (s + 1 < path->ns) ? path->start[s + 1] : path->n, n = b - a; if (n < 2) continue;
    float *q = malloc((size_t)n * 2 * sizeof(float)); if (!q) return; memcpy(q, path->pt + (size_t)a * 2, (size_t)n * 2 * sizeof(float));
    to_device(&S(c)->m, q, n);
    bool closed = path->closed[s] || p->style != Paint_Style_STROKE;     /* fill sempre fecha */
    draw_poly(c, q, n, path->closed[s], p); (void)closed; free(q);
  }
}

/* ---------------- Bitmap ---------------- */
void Canvas_drawBitmapRect(Canvas *c, const Bitmap *b, const Rect *src, const RectF *dst, const Paint *p) {
  if (!b || b->recycled) return;
  CState *st = S(c); Paint def; if (!p) { Paint_init(&def, 0); p = &def; }
  Rect sr = src ? *src : (Rect){0, 0, b->width, b->height};
  sr.left = AP_MAX(sr.left, 0); sr.top = AP_MAX(sr.top, 0); sr.right = AP_MIN(sr.right, b->width); sr.bottom = AP_MIN(sr.bottom, b->height);
  float dw = RectF_width(dst), dh = RectF_height(dst), sw = (float)Rect_width(&sr), sh = (float)Rect_height(&sr);
  if (dw <= 0 || dh <= 0 || sw <= 0 || sh <= 0) return;
  Matrix inv; if (!Matrix_invert(&st->m, &inv)) return;
  float q[8] = { dst->left, dst->top, dst->right, dst->top, dst->right, dst->bottom, dst->left, dst->bottom }; to_device(&st->m, q, 4);
  float mnx, mny, mxx, mxy; poly_bounds(q, 4, &mnx, &mny, &mxx, &mxy);
  int x0 = AP_MAX(st->cl, (int)floorf(mnx)), x1 = AP_MIN(st->cr, (int)ceilf(mxx)), y0 = AP_MAX(st->ct, (int)floorf(mny)), y1 = AP_MIN(st->cb, (int)ceilf(mxy));
  bool smooth = (p->flags & Paint_FILTER_BITMAP_FLAG) && (fabsf(dw - sw) > .01f || fabsf(dh - sh) > .01f || !axis_aligned(&st->m));
  float kx = sw / dw, ky = sh / dh; int alpha = Color_alpha(p->color), bw = b->width;
  for (int y = y0; y < y1; y++) {
    uint32_t *row = c->bmp->pixels + (size_t)y * c->bmp->width;
    for (int x = x0; x < x1; x++) {
      float lx = x + .5f, ly = y + .5f; Matrix_mapPoint(&inv, &lx, &ly);
      if (lx < dst->left || lx >= dst->right || ly < dst->top || ly >= dst->bottom) continue;
      float u = sr.left + (lx - dst->left) * kx, v = sr.top + (ly - dst->top) * ky; ColorInt px;
      if (!smooth) {
        int ix = clampi((int)u, sr.left, sr.right - 1), iy = clampi((int)v, sr.top, sr.bottom - 1); px = b->pixels[(size_t)iy * bw + ix];
      } else {
        float fu = u - .5f, fv = v - .5f; int ix = (int)floorf(fu), iy = (int)floorf(fv); float tx = fu - ix, ty = fv - iy; ColorInt t4[4]; float w4[4] = { (1-tx)*(1-ty), tx*(1-ty), (1-tx)*ty, tx*ty };
        for (int k = 0; k < 4; k++) t4[k] = b->pixels[(size_t)clampi(iy + (k >> 1), sr.top, sr.bottom - 1) * bw + clampi(ix + (k & 1), sr.left, sr.right - 1)];
        float pa = 0, pr = 0, pg = 0, pb = 0;                                       /* interpola pre-multiplicado */
        for (int k = 0; k < 4; k++) { float a = Color_alpha(t4[k]) * w4[k]; pa += a; pr += Color_red(t4[k]) * a; pg += Color_green(t4[k]) * a; pb += Color_blue(t4[k]) * a; }
        px = pa > 0 ? Color_argb(clamp8f(pa), clamp8f(pr / pa), clamp8f(pg / pa), clamp8f(pb / pa)) : 0;
      }
      if (b->config == Bitmap_Config_ALPHA_8) px = (px & 0xFF000000u) | (p->color & 0x00FFFFFFu);
      if (alpha != 255) px = (px & 0x00FFFFFFu) | ((uint32_t)(Color_alpha(px) * alpha / 255) << 24);
      put_px(&row[x], apply_filter(p->colorFilter, px), p);
    }
  }
}
void Canvas_drawBitmap(Canvas *c, const Bitmap *b, float left, float top, const Paint *p) {
  if (!b) return; RectF d = { left, top, left + b->width, top + b->height }; Canvas_drawBitmapRect(c, b, NULL, &d, p);
}
void Canvas_drawNinePatch(Canvas *c, const Bitmap *s, int l, int t, int r, int b, const RectF *d, const Paint *p) {
  float xs[4] = { d->left, d->left + l, d->right - r, d->right }, ys[4] = { d->top, d->top + t, d->bottom - b, d->bottom };
  int sx[4] = { 0, l, s->width - r, s->width }, sy[4] = { 0, t, s->height - b, s->height };
  if (xs[1] > xs[2]) xs[1] = xs[2] = (xs[1] + xs[2]) * .5f; if (ys[1] > ys[2]) ys[1] = ys[2] = (ys[1] + ys[2]) * .5f;
  for (int j = 0; j < 3; j++) for (int i = 0; i < 3; i++) {
    Rect sr = { sx[i], sy[j], sx[i+1], sy[j+1] }; RectF dr = { xs[i], ys[j], xs[i+1], ys[j+1] }; Canvas_drawBitmapRect(c, s, &sr, &dr, p);
  }
}

/* ---------------- Texto ---------------- */
static const uint8_t *glyph8(uint32_t cp) {
  if (cp < 128) return (const uint8_t *)font8x8_basic[cp];
  if (cp >= 0xA0 && cp <= 0xFF) return (const uint8_t *)font8x8_ext_latin[cp - 0xA0];
  return (const uint8_t *)font8x8_basic['?'];
}
void Canvas_drawText(Canvas *c, const char *text, float x, float y, const Paint *p) {
  if (!text) return; CState *st = S(c); float sc = mat_scale(&st->m);
  Paint tp = *p; tp.textSize = p->textSize * sc;                     /* texto desenhado ja em px de dispositivo */
  float total = Paint_measureText(&tp, text), ox = x, oy = y; Matrix_mapPoint(&st->m, &ox, &oy);
  if (p->align == Paint_Align_CENTER) ox -= total / 2; else if (p->align == Paint_Align_RIGHT) ox -= total;
  Matrix id; Matrix_reset(&id); Src s; src_init(&s, p, &id);
  ColorInt base = apply_filter(p->colorFilter, p->color);
  int passes = (p->fakeBold || (p->typeface && (p->typeface->style & Typeface_BOLD))) ? 2 : 1;
  for (int pass = 0; pass < passes; pass++) {
    float cx = ox + pass * fmaxf(1.f, tp.textSize * 0.04f);
    for (const char *q = text; *q;) {
      uint32_t cp = utf8_next(&q); float adv = glyph_advance(&tp, cp);
      if (tt_ok(p)) {
        const stbtt_fontinfo *fi = &p->typeface->info; float ssc = stbtt_ScaleForPixelHeight(fi, tp.textSize); int w, h, xo, yo;
        unsigned char *bm = stbtt_GetCodepointBitmap(fi, ssc, ssc, (int)cp, &w, &h, &xo, &yo);
        if (bm) {
          for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) {
            int px = (int)floorf(cx) + xo + i, py = (int)floorf(oy) + yo + j;
            if (px < st->cl || px >= st->cr || py < st->ct || py >= st->cb || !bm[j * w + i]) continue;
            ColorInt col = base; col = (col & 0x00FFFFFFu) | ((uint32_t)(Color_alpha(col) * bm[j * w + i] / 255) << 24);
            put_px(&c->bmp->pixels[(size_t)py * c->bmp->width + px], col, p);
          }
          stbtt_FreeBitmap(bm, NULL);
        }
      } else {
        const uint8_t *g = glyph8(cp); float cw = adv / 8.f, chh = tp.textSize * 0.8f / 8.f, top = oy - tp.textSize * 0.8f;
        for (int gy = 0; gy < 8; gy++) for (int gx = 0; gx < 8; gx++) {
          if (!((g[gy] >> gx) & 1)) continue;                                  /* font8x8: bit0 = coluna esquerda */
          int ax = (int)floorf(cx + gx * cw + .5f), bx = (int)floorf(cx + (gx + 1) * cw + .5f); if (bx <= ax) bx = ax + 1;
          int ay = (int)floorf(top + gy * chh + .5f), by = (int)floorf(top + (gy + 1) * chh + .5f); if (by <= ay) by = ay + 1;
          for (int py = ay; py < by; py++) fill_span(c, py, ax, bx, &s);
        }
      }
      cx += adv;
    }
  }
}
