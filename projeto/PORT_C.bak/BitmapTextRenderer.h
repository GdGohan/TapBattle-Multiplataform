/* j2c v4: BitmapTextRenderer (de BitmapTextRenderer.java) */
#ifndef J2C_BITMAPTEXTRENDERER_H
#define J2C_BITMAPTEXTRENDERER_H

typedef struct BitmapTextRenderer {
    int32_t __cls;
    Canvas * canvas;
    J2CList * fonts;
    float ypos;
    int32_t drawCount;
    Paint * paint;
    int32_t lastRgb;
    LightingColorFilter * tint;
} BitmapTextRenderer;

extern const char * BitmapTextRenderer_TAG;

void BitmapTextRenderer___init(BitmapTextRenderer *self, Canvas * canvas, J2CList * fonts);
BitmapTextRenderer *BitmapTextRenderer_new(Canvas * canvas, J2CList * fonts);
void BitmapTextRenderer_setCanvas(BitmapTextRenderer *self, Canvas * c);
bool BitmapTextRenderer_canRender(BitmapTextRenderer *self, const char * str);
void BitmapTextRenderer_setY(BitmapTextRenderer *self, float y);
float BitmapTextRenderer_getY(BitmapTextRenderer *self);
int32_t BitmapTextRenderer_getDrawCount(BitmapTextRenderer *self);
BitmapFont * BitmapTextRenderer_findFont(BitmapTextRenderer *self, uint16_t c);
float BitmapTextRenderer_textWidth(BitmapTextRenderer *self, const char * str, int32_t size);
bool BitmapTextRenderer_checkString(BitmapTextRenderer *self, const char * str);
RectF * BitmapTextRenderer_drawString(BitmapTextRenderer *self, const char * str, int32_t size, int32_t r, int32_t g, int32_t b, int32_t a);
void BitmapTextRenderer_drawChar(BitmapTextRenderer *self, BitmapFont * font, uint16_t c, float x, float y, int32_t size, int32_t r, int32_t g, int32_t b, int32_t a);
AccentCombo * BitmapTextRenderer_getAccentCombo(BitmapTextRenderer *self, uint16_t c);
void BitmapTextRenderer__clinit(void);
#endif
