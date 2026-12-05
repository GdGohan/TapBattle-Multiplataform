#ifndef ANDROID_GRAPHICS_H
#define ANDROID_GRAPHICS_H
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
/* android.graphics.* e android.opengl.Matrix. Pixels sao ARGB_8888 (0xAARRGGBB),
 * alfa NAO pre-multiplicado (o blend do PSP/GU tambem e "straight alpha"). */

typedef uint32_t ColorInt;

/* ---------------- Color ---------------- */
#define Color_BLACK       0xFF000000u
#define Color_WHITE       0xFFFFFFFFu
#define Color_RED         0xFFFF0000u
#define Color_GREEN       0xFF00FF00u
#define Color_BLUE        0xFF0000FFu
#define Color_YELLOW      0xFFFFFF00u
#define Color_GRAY        0xFF888888u
#define Color_TRANSPARENT 0x00000000u
#define Color_alpha(c) ((int)(((c) >> 24) & 0xFF))
#define Color_red(c)   ((int)(((c) >> 16) & 0xFF))
#define Color_green(c) ((int)(((c) >> 8) & 0xFF))
#define Color_blue(c)  ((int)((c) & 0xFF))
#define Color_argb(a,r,g,b) ((ColorInt)((((uint32_t)(a)&0xFF)<<24)|(((uint32_t)(r)&0xFF)<<16)|(((uint32_t)(g)&0xFF)<<8)|((uint32_t)(b)&0xFF)))
#define Color_rgb(r,g,b) Color_argb(255,r,g,b)
ColorInt Color_parseColor(const char *s, void *unused);   /* "#RRGGBB", "#AARRGGBB", "red"...; invalida = branco (o Java lanca excecao) */
void     Color_colorToHSV(ColorInt c, float hsv[3]);       /* h 0..360, s,v 0..1 */
ColorInt Color_HSVToColor(int alpha, const float hsv[3]);

/* ---------------- Rect / RectF / PointF ---------------- */
typedef struct { int left, top, right, bottom; } Rect;
typedef struct { float left, top, right, bottom; } RectF;
typedef struct { float x, y; } PointF;
static inline int   Rect_width(const Rect *r)   { return r->right - r->left; }
static inline int   Rect_height(const Rect *r)  { return r->bottom - r->top; }
static inline void  Rect_set(Rect *r, int l, int t, int rr, int b) { r->left=l; r->top=t; r->right=rr; r->bottom=b; }
static inline RectF *RectF_newv(float l, float t, float r, float bt) { RectF *p = (RectF *)calloc(1, sizeof *p); if (p) { p->left = l; p->top = t; p->right = r; p->bottom = bt; } return p; }   /* new RectF(l,t,r,b) */
static inline float RectF_width(const RectF *r)  { return r->right - r->left; }
static inline float RectF_height(const RectF *r) { return r->bottom - r->top; }
static inline float RectF_centerX(const RectF *r){ return (r->left + r->right) * 0.5f; }
static inline float RectF_centerY(const RectF *r){ return (r->top + r->bottom) * 0.5f; }
static inline void  RectF_set(RectF *r, float l, float t, float rr, float b) { r->left=l; r->top=t; r->right=rr; r->bottom=b; }
static inline bool  RectF_contains(const RectF *r, float x, float y) { return x >= r->left && x < r->right && y >= r->top && y < r->bottom; }

/* ---------------- Bitmap / BitmapFactory ---------------- */
typedef enum { Bitmap_Config_ARGB_8888 = 0, Bitmap_Config_ALPHA_8 = 1 } BitmapConfig;
typedef enum { Bitmap_CompressFormat_PNG = 0 } BitmapCompressFormat;
typedef struct Bitmap {
  int width, height;
  BitmapConfig config;
  uint32_t *pixels;       /* ARGB, width*height */
  bool recycled;
} Bitmap;
Bitmap *Bitmap_createBitmap(int w, int h, BitmapConfig cfg);                 /* transparente */
Bitmap *Bitmap_createBitmapSub(const Bitmap *src, int x, int y, int w, int h);/* createBitmap(src,x,y,w,h) */
Bitmap *Bitmap_createBitmapFromColors(const ColorInt *colors, int offset, int stride, int w, int h, BitmapConfig cfg);
Bitmap *Bitmap_createScaledBitmap(const Bitmap *src, int w, int h, bool filter);
Bitmap *Bitmap_copy(const Bitmap *src, BitmapConfig cfg, bool mutableCopy);
static inline int Bitmap_getWidth(const Bitmap *b)  { return b->width; }
static inline int Bitmap_getHeight(const Bitmap *b) { return b->height; }
int   Bitmap_getByteCount(const Bitmap *b);
void  Bitmap_recycle(Bitmap *b);       /* libera so os pixels (width/height/recycled continuam validos) */
void  Bitmap_destroy(Bitmap *b);       /* recycle + libera a struct: use quando nao ha mais referencias */
void  Bitmap_eraseColor(Bitmap *b, ColorInt c);
void  Bitmap_getPixels(const Bitmap *b, ColorInt *out, int offset, int stride, int x, int y, int w, int h);
void  Bitmap_setPixels(Bitmap *b, const ColorInt *px, int offset, int stride, int x, int y, int w, int h);
ColorInt Bitmap_getPixel(const Bitmap *b, int x, int y);
void  Bitmap_setPixel(Bitmap *b, int x, int y, ColorInt c);
/* compress(PNG): escreve num buffer alocado (free()). */
bool  Bitmap_compressPNG(const Bitmap *b, uint8_t **out, size_t *outLen);
bool  Bitmap_compressToFile(const Bitmap *b, BitmapCompressFormat f, int quality, const char *path);

typedef struct {
  bool inJustDecodeBounds;
  int  inSampleSize;            /* 0/1 = sem reducao */
  bool inMutable;
  BitmapConfig inPreferredConfig;
  int  outWidth, outHeight;     /* preenchidos pelo decode */
} BitmapFactory_Options;
void    BitmapFactory_Options_init(BitmapFactory_Options *o);
/* PNG/JPEG/BMP/GIF(1o frame)/TGA via stb_image. Retorna NULL em falha
 * (ou quando inJustDecodeBounds=true; nesse caso outWidth/outHeight sao preenchidos). */
static inline BitmapFactory_Options *Options_new(void) { return (BitmapFactory_Options *)calloc(1, sizeof(BitmapFactory_Options)); }   /* new BitmapFactory.Options() */
Bitmap *BitmapFactory_decodeFile(const char *path, BitmapFactory_Options *o);
Bitmap *BitmapFactory_decodeByteArray(const uint8_t *data, int offset, int length, BitmapFactory_Options *o);
Bitmap *BitmapFactory_decodeStream(FILE *f, BitmapFactory_Options *o);

/* ---------------- Matrix 2D (android.graphics.Matrix) ---------------- */
typedef struct { float m[9]; } Matrix;      /* linha-major: [sx kx tx; ky sy ty; 0 0 1] */
void Matrix_reset(Matrix *m);
void Matrix_postScale(Matrix *m, float sx, float sy);
void Matrix_postTranslate(Matrix *m, float dx, float dy);
void Matrix_preTranslate(Matrix *m, float dx, float dy);
void Matrix_preScale(Matrix *m, float sx, float sy);
void Matrix_preRotate(Matrix *m, float degrees);
void Matrix_mapPoint(const Matrix *m, float *x, float *y);
bool Matrix_invert(const Matrix *m, Matrix *inv);
void Matrix_postConcat(Matrix *m, const Matrix *other);   /* m = other * m */
void Matrix_preConcat(Matrix *m, const Matrix *other);    /* m = m * other */

/* ---------------- android.opengl.Matrix (4x4 column-major, float[16]) ---------------- */
void GLMatrix_setIdentityM(float *sm, int off);
void GLMatrix_multiplyMM(float *r, int ro, const float *lhs, int lo, const float *rhs, int rho);
void GLMatrix_multiplyMV(float *rv, int ro, const float *m, int mo, const float *v, int vo);
void GLMatrix_translateM(float *m, int off, float x, float y, float z);
void GLMatrix_scaleM(float *m, int off, float x, float y, float z);
void GLMatrix_rotateM(float *m, int off, float a, float x, float y, float z);
void GLMatrix_orthoM(float *m, int off, float l, float r, float b, float t, float n, float f);
void GLMatrix_frustumM(float *m, int off, float l, float r, float b, float t, float n, float f);
bool GLMatrix_invertM(float *inv, int io, const float *m, int mo);

/* ---------------- Typeface ---------------- */
typedef struct Typeface Typeface;
extern Typeface *const Typeface_DEFAULT, *const Typeface_DEFAULT_BOLD, *const Typeface_MONOSPACE;
enum { Typeface_NORMAL = 0, Typeface_BOLD = 1, Typeface_ITALIC = 2, Typeface_BOLD_ITALIC = 3 };
Typeface *Typeface_create(Typeface *family, int style);
Typeface *Typeface_createFromFile(const char *path);       /* TTF/OTF via stb_truetype; NULL se falhar */
bool Typeface_loadDefaultFrom(const char *dir);           /* <dir>/font.ttf -> DEFAULT/BOLD/MONOSPACE */

/* ---------------- ColorFilter / Shader / Xfermode ---------------- */
typedef enum { PorterDuff_CLEAR, PorterDuff_SRC, PorterDuff_DST, PorterDuff_SRC_OVER, PorterDuff_DST_OVER,
  PorterDuff_SRC_IN, PorterDuff_DST_IN, PorterDuff_SRC_OUT, PorterDuff_DST_OUT, PorterDuff_SRC_ATOP,
  PorterDuff_DST_ATOP, PorterDuff_XOR, PorterDuff_ADD, PorterDuff_MULTIPLY, PorterDuff_SCREEN,
  PorterDuff_DARKEN, PorterDuff_LIGHTEN } PorterDuffMode;
typedef struct ColorFilter ColorFilter;
ColorFilter *ColorMatrixColorFilter_new(const float matrix[20]);          /* ColorMatrix 4x5 */
ColorFilter *LightingColorFilter_new(ColorInt mul, ColorInt add);
ColorFilter *PorterDuffColorFilter_new(ColorInt color, PorterDuffMode mode);
void         ColorFilter_free(ColorFilter *f);
typedef struct Shader Shader;
Shader *LinearGradient_new(float x0, float y0, float x1, float y1, const ColorInt *colors, const float *pos, int n);
Shader *RadialGradient_new(float cx, float cy, float radius, const ColorInt *colors, const float *pos, int n);
void    Shader_free(Shader *s);

/* ---------------- Paint ---------------- */
#define Paint_ANTI_ALIAS_FLAG   0x01
#define Paint_FILTER_BITMAP_FLAG 0x02
typedef enum { Paint_Style_FILL, Paint_Style_STROKE, Paint_Style_FILL_AND_STROKE } PaintStyle;
typedef enum { Paint_Join_MITER, Paint_Join_ROUND, Paint_Join_BEVEL } PaintJoin;
typedef enum { Paint_Align_LEFT, Paint_Align_CENTER, Paint_Align_RIGHT } PaintAlign;
typedef struct { float top, ascent, descent, bottom, leading; } Paint_FontMetrics;
typedef struct Paint {
  ColorInt color; PaintStyle style; float strokeWidth; PaintJoin join; PaintAlign align;
  float textSize; int flags; bool fakeBold; Typeface *typeface;
  ColorFilter *colorFilter; Shader *shader; bool useXfermode; PorterDuffMode xfermode;
} Paint;
void  Paint_init(Paint *p, int flags);                 /* new Paint(flags) */
Paint *Paint_new(int flags);                           /* new Paint(flags) no heap (codigo traduzido: TournamentBracketView, NewMenu) */
void  Paint_setColor(Paint *p, ColorInt c);
void  Paint_setARGB(Paint *p, int a, int r, int g, int b);
void  Paint_setAlpha(Paint *p, int a);                 /* troca so o alfa da cor */
void  Paint_setStyle(Paint *p, PaintStyle s);
void  Paint_setStrokeWidth(Paint *p, float w);
void  Paint_setStrokeJoin(Paint *p, PaintJoin j);
void  Paint_setTextSize(Paint *p, float s);
float Paint_getTextSize(const Paint *p);
void  Paint_setTextAlign(Paint *p, PaintAlign a);
void  Paint_setTypeface(Paint *p, Typeface *t);
void  Paint_setFakeBoldText(Paint *p, bool b);
void  Paint_setAntiAlias(Paint *p, bool b);
void  Paint_setFilterBitmap(Paint *p, bool b);
void  Paint_setColorFilter(Paint *p, ColorFilter *f);
void  Paint_setShader(Paint *p, Shader *s);
void  Paint_setXfermode(Paint *p, void *enable, void *m);   /* aceita bool/PorterDuffXfermode traduzidos */
float Paint_measureText(const Paint *p, const char *utf8);
int   Paint_getTextWidths(const Paint *p, const char *utf8, float *widths);   /* retorna n chars */
static inline int Paint_getTextWidthsRange(const Paint *p, const char *utf8, int start, int count, float *widths) { (void)start; (void)count; return Paint_getTextWidths(p, utf8, widths); }
float Paint_getFontMetrics(const Paint *p, Paint_FontMetrics *fm);            /* retorna altura da linha */
static inline void *Paint_getFontMetricsObject(const Paint *p) {
    static Paint_FontMetrics fm;
    Paint_getFontMetrics(p, &fm);
    return (void *)&fm;
}

/* ---------------- Path ---------------- */
typedef struct Path Path;
Path *Path_new(void);
void  Path_free(Path *p);
void  Path_reset(Path *p);
void  Path_moveTo(Path *p, float x, float y);
void  Path_lineTo(Path *p, float x, float y);
void  Path_close(Path *p);

/* ---------------- Canvas (rasterizador por software sobre um Bitmap) ---------------- */
typedef struct Canvas Canvas;
Canvas *Canvas_new(Bitmap *target);
void    Canvas_free(Canvas *c);
int     Canvas_getWidth(const Canvas *c);
int     Canvas_getHeight(const Canvas *c);
int     Canvas_save(Canvas *c);
int     Canvas_saveLayer(Canvas *c, float l, float t, float r, float b, const Paint *p);  /* ver README: = save() */
void    Canvas_restore(Canvas *c);
void    Canvas_translate(Canvas *c, float dx, float dy);
void    Canvas_scale(Canvas *c, float sx, float sy);
void    Canvas_rotate(Canvas *c, float degrees);
void    Canvas_clipRect(Canvas *c, float l, float t, float r, float b);
void    Canvas_drawColor(Canvas *c, ColorInt color);
void    Canvas_drawBitmap(Canvas *c, const Bitmap *b, float left, float top, const Paint *p);
void    Canvas_drawBitmapRect(Canvas *c, const Bitmap *b, const Rect *src, const RectF *dst, const Paint *p);
static inline void Canvas_drawBitmapMatrix(Canvas *c, const Bitmap *b, const Matrix *m, const Paint *p) {
    if (!c || !b) return;
    Canvas_save(c);
    if (m) { Canvas_translate(c, m->m[2], m->m[5]); Canvas_scale(c, m->m[0], m->m[4]); }
    Canvas_drawBitmap(c, b, 0, 0, p);
    Canvas_restore(c);
}
static inline void Canvas_drawBitmapRects(Canvas *c, const Bitmap *b, const Rect *src, const Rect *dst, const Paint *p) {
    RectF f = {0, 0, 0, 0};
    if (dst) { f.left = (float)dst->left; f.top = (float)dst->top; f.right = (float)dst->right; f.bottom = (float)dst->bottom; }
    Canvas_drawBitmapRect(c, b, src, dst ? &f : NULL, p);
}
void    Canvas_drawRect(Canvas *c, float l, float t, float r, float b, const Paint *p);
void    Canvas_drawRoundRect(Canvas *c, const RectF *r, float rx, float ry, const Paint *p);
void    Canvas_drawCircle(Canvas *c, float cx, float cy, float radius, const Paint *p);
void    Canvas_drawLine(Canvas *c, float x0, float y0, float x1, float y1, const Paint *p);
void    Canvas_drawPath(Canvas *c, const Path *path, const Paint *p);
void    Canvas_drawText(Canvas *c, const char *utf8, float x, float y, const Paint *p);

/* ---------------- NinePatch (NinePatchLoader/ThreePartDrawable) ---------------- */
/* Desenha 'src' (imagem .9 ja sem a borda de 1px) esticando o centro. l/t/r/b = margens fixas. */
void Canvas_drawNinePatch(Canvas *c, const Bitmap *src, int l, int t, int r, int b, const RectF *dst, const Paint *p);
#endif
