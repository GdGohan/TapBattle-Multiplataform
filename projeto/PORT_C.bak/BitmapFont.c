/* j2c v4: BitmapFont */
#include "j2c_all.h"

void BitmapFont___init(BitmapFont *self, Bitmap * bitmap, const char * charMap, int32_t charWidth, int32_t charHeight, int32_t columns) {
    if (!self) return;
    (self->bitmap = bitmap);
    (self->charMap = J2C_strkeep(charMap));
    (self->charWidth = charWidth);
    (self->charHeight = charHeight);
    (self->columns = columns);
}

BitmapFont *BitmapFont_new(Bitmap * bitmap, const char * charMap, int32_t charWidth, int32_t charHeight, int32_t columns) {
    BitmapFont *self = (BitmapFont *)J2C_OBJECT_CALLOC(1, sizeof(BitmapFont));
    if (!self) return NULL;
    self->__cls = BitmapFont_CLSID;
    BitmapFont___init(self, bitmap, charMap, charWidth, charHeight, columns);
    return self;
}

/* completo: 0 TODO */
int32_t BitmapFont_getCharIndex(BitmapFont *self, uint16_t c) {
    return Str_indexOfC(self->charMap, c);
}

