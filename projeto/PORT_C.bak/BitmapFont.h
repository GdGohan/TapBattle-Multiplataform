/* j2c v4: BitmapFont (de BitmapFont.java) */
#ifndef J2C_BITMAPFONT_H
#define J2C_BITMAPFONT_H

typedef struct BitmapFont {
    int32_t __cls;
    Bitmap * bitmap;
    const char * charMap;
    int32_t charWidth;
    int32_t charHeight;
    int32_t columns;
} BitmapFont;


void BitmapFont___init(BitmapFont *self, Bitmap * bitmap, const char * charMap, int32_t charWidth, int32_t charHeight, int32_t columns);
BitmapFont *BitmapFont_new(Bitmap * bitmap, const char * charMap, int32_t charWidth, int32_t charHeight, int32_t columns);
int32_t BitmapFont_getCharIndex(BitmapFont *self, uint16_t c);
#endif
