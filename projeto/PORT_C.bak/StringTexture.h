/* j2c v4: StringTexture (de StringTexture.java) */
#ifndef J2C_STRINGTEXTURE_H
#define J2C_STRINGTEXTURE_H

typedef struct StringTexture {
    int32_t __cls;
    int32_t * tex;
    Bitmap * _base;
    int32_t ypos;
    int32_t drawCount;
    bool bFirstFlash;
    Canvas * canvas;
    Paint * paint;
    BitmapTextRenderer * renderer;
    bool newfont;
    Typeface * face;
} StringTexture;

extern const char * StringTexture_TAG;
extern Typeface * StringTexture_vf;
extern float * StringTexture_era;
extern int32_t StringTexture_cacheMode;
extern int64_t StringTexture_cacheStamp;
extern Typeface * StringTexture_cacheFace;
extern J2CList * StringTexture_cacheList;

void StringTexture___init(StringTexture *self);
StringTexture *StringTexture_new(void);
J2CList * StringTexture_loadBitmapFonts(int32_t count, bool fromAssets);
void StringTexture_loadFont(StringTexture *self);
bool StringTexture_CreateBitmap(StringTexture *self, int32_t i, int32_t i2);
void StringTexture_Dispose(StringTexture *self, GL10 * gl10);
void StringTexture_invalidateGL(StringTexture *self);
int32_t StringTexture_GetHeight(StringTexture *self);
int32_t StringTexture_GetImage(StringTexture *self);
int32_t StringTexture_GetWidth(StringTexture *self);
void StringTexture_clear(StringTexture *self);
float StringTexture_textWidth(StringTexture *self, const char * str, int32_t size);
RectF * StringTexture_drawString(StringTexture *self, const char * str, int32_t size, int32_t r, int32_t g, int32_t b, int32_t a);
void StringTexture_flash(StringTexture *self, GL10 * gl10);
void StringTexture__clinit(void);
#endif
