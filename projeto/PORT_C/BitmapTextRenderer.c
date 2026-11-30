/* j2c v4: BitmapTextRenderer */
#include "j2c_all.h"

const char * BitmapTextRenderer_TAG;
void BitmapTextRenderer___init(BitmapTextRenderer *self, Canvas * canvas, J2CList * fonts) {
    if (!self) return;
    (self->canvas = canvas);
    (self->fonts = fonts);
}

BitmapTextRenderer *BitmapTextRenderer_new(Canvas * canvas, J2CList * fonts) {
    BitmapTextRenderer *self = (BitmapTextRenderer *)J2C_OBJECT_CALLOC(1, sizeof(BitmapTextRenderer));
    if (!self) return NULL;
    self->__cls = BitmapTextRenderer_CLSID;
    self->ypos = 0;
    self->drawCount = 0;
    self->paint = J2C_TODO("new de classe externa", "Paint");
    self->lastRgb = (-1);
    self->tint = NULL;
    BitmapTextRenderer___init(self, canvas, fonts);
    return self;
}

/* completo: 0 TODO */
void BitmapTextRenderer_setCanvas(BitmapTextRenderer *self, Canvas * c) {
    (self->canvas = c);
}

/* parcial: 1 TODO */
bool BitmapTextRenderer_canRender(BitmapTextRenderer *self, const char * str) {
    for (int32_t i = 0; (i < Str_len(str)); (i++)) {
        {
        uint16_t c = Str_charAt(str, i);
        if (J2C_TODO("Java boxed static API", "Character.isWhitespace")) {
            continue;
        }
        if ((BitmapTextRenderer_findFont(self, c) != NULL)) {
            continue;
        }
        AccentCombo * combo = BitmapTextRenderer_getAccentCombo(self, c);
        if (((combo != NULL) && (BitmapTextRenderer_findFont(self, combo->base) != NULL))) {
            continue;
        }
        return false;
        }
    }
    return true;
}

/* completo: 0 TODO */
void BitmapTextRenderer_setY(BitmapTextRenderer *self, float y) {
    (self->ypos = y);
}

/* completo: 0 TODO */
float BitmapTextRenderer_getY(BitmapTextRenderer *self) {
    return self->ypos;
}

/* completo: 0 TODO */
int32_t BitmapTextRenderer_getDrawCount(BitmapTextRenderer *self) {
    return self->drawCount;
}

/* completo: 0 TODO */
BitmapFont * BitmapTextRenderer_findFont(BitmapTextRenderer *self, uint16_t c) {
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(self->fonts); j2c_iNone++) {
        BitmapFont * f = (BitmapFont *)J2CList_get(self->fonts, j2c_iNone);
        {
        if ((BitmapFont_getCharIndex(f, c) != (-1))) {
            {
            return f;
            }
        }
        }
    }
    return NULL;
}

/* completo: 0 TODO */
float BitmapTextRenderer_textWidth(BitmapTextRenderer *self, const char * str, int32_t size) {
    if ((self->ypos >= 512)) {
        return 0;
    }
    float total = 0;
    for (int32_t i = 0; (i < Str_len(str)); (i++)) {
        {
        uint16_t c = Str_charAt(str, i);
        AccentCombo * combo = BitmapTextRenderer_getAccentCombo(self, c);
        if ((combo != NULL)) {
            {
            BitmapFont * font = BitmapTextRenderer_findFont(self, combo->base);
            if ((font != NULL)) {
                {
                float scale = (size / ((float)(font->charHeight)));
                (total += (font->charWidth * scale));
                }
            } else {
                {
                (total += size);
                }
            }
            continue;
            }
        }
        BitmapFont * font = BitmapTextRenderer_findFont(self, c);
        if ((font == NULL)) {
            {
            (total += size);
            continue;
            }
        }
        float scale = (size / ((float)(font->charHeight)));
        (total += (font->charWidth * scale));
        }
    }
    return total;
}

/* parcial: 1 TODO */
bool BitmapTextRenderer_checkString(BitmapTextRenderer *self, const char * str) {
    for (int32_t i = 0; (i < Str_len(str)); (i++)) {
        {
        uint16_t c = Str_charAt(str, i);
        BitmapFont * font = BitmapTextRenderer_findFont(self, c);
        if ((font == NULL)) {
            Toast_show(Toast_makeText(Utility_activ, "font is null", 1));
        } else if ((BitmapTextRenderer_getAccentCombo(self, c) == NULL)) {
            Toast_show(Toast_makeText(Utility_activ, "getAccentCombo(c) is null", 1));
        }
        if ((((!J2C_TODO("Java boxed static API", "Character.isWhitespace")) && (font == NULL)) && (BitmapTextRenderer_getAccentCombo(self, c) == NULL))) {
            {
            return false;
            }
        }
        }
    }
    return true;
}

/* parcial: 1 TODO */
RectF * BitmapTextRenderer_drawString(BitmapTextRenderer *self, const char * str, int32_t size, int32_t r, int32_t g, int32_t b, int32_t a) {
    if ((self->ypos >= 512)) {
        return NULL;
    }
    float startX = 0;
    float drawX = startX;
    float drawY = self->ypos;
    float maxLineHeight = 0;
    float totalWidth = 0;
    for (int32_t i = 0; (i < Str_len(str)); (i++)) {
        {
        uint16_t c = Str_charAt(str, i);
        if ((c == '\n')) {
            {
            (totalWidth = fmax(totalWidth, drawX));
            (drawX = startX);
            (drawY += maxLineHeight);
            (maxLineHeight = size);
            continue;
            }
        }
        if ((c == '\r')) {
            {
            continue;
            }
        }
        if ((c == '\t')) {
            {
            (drawX += (size * 3.5f));
            continue;
            }
        }
        AccentCombo * combo = NULL;
        if ((BitmapTextRenderer_findFont(self, c) == NULL)) {
            {
            (combo = BitmapTextRenderer_getAccentCombo(self, c));
            }
        }
        if ((combo != NULL)) {
            {
            BitmapFont * baseFont = BitmapTextRenderer_findFont(self, combo->base);
            BitmapFont * accentFont = BitmapTextRenderer_findFont(self, combo->accent);
            if ((baseFont != NULL)) {
                {
                float scale = (size / ((float)(baseFont->charHeight)));
                BitmapTextRenderer_drawChar(self, baseFont, combo->base, drawX, drawY, size, r, g, b, a);
                if ((accentFont != NULL)) {
                    {
                    float accentY = (drawY - ((baseFont->charHeight * scale) * combo->accentOffsetY));
                    BitmapTextRenderer_drawChar(self, accentFont, combo->accent, drawX, accentY, size, r, g, b, a);
                    }
                }
                (drawX += (baseFont->charWidth * scale));
                (maxLineHeight = fmax(maxLineHeight, (baseFont->charHeight * scale)));
                }
            } else {
                {
                (drawX += size);
                (maxLineHeight = fmax(maxLineHeight, size));
                }
            }
            continue;
            }
        }
        BitmapFont * font = BitmapTextRenderer_findFont(self, c);
        if ((font == NULL)) {
            {
            (drawX += size);
            (maxLineHeight = fmax(maxLineHeight, size));
            continue;
            }
        }
        float scale = (size / ((float)(font->charHeight)));
        BitmapTextRenderer_drawChar(self, font, c, drawX, drawY, size, r, g, b, a);
        (drawX += (font->charWidth * scale));
        (maxLineHeight = fmax(maxLineHeight, (font->charHeight * scale)));
        }
    }
    (totalWidth = fmax(totalWidth, drawX));
    RectF * rect = J2C_TODO("new de classe externa", "RectF");
    (self->ypos = (drawY + maxLineHeight));
    (self->drawCount++);
    return rect;
}

/* parcial: 2 TODO */
void BitmapTextRenderer_drawChar(BitmapTextRenderer *self, BitmapFont * font, uint16_t c, float x, float y, int32_t size, int32_t r, int32_t g, int32_t b, int32_t a) {
    float scale = (size / ((float)(font->charHeight)));
    int32_t index = BitmapFont_getCharIndex(font, c);
    if ((index == (-1))) {
        return;
    }
    int32_t srcX = ((index % font->columns) * font->charWidth);
    int32_t srcY = ((index / font->columns) * font->charHeight);
    Rect * src = J2C_TODO("new de classe externa", "Rect");
    Rect * dst = J2C_TODO("new de classe externa", "Rect");
    Paint_setFilterBitmap(self->paint, false);
    Paint_setAntiAlias(self->paint, false);
    int32_t rgb = ((((r & 255) << 16) | ((g & 255) << 8)) | (b & 255));
    if ((rgb != self->lastRgb)) {
        {
        (self->tint = ((rgb == 0xFFFFFF) ? NULL : LightingColorFilter_new((0xFF000000 | rgb), 0)));
        (self->lastRgb = rgb);
        }
    }
    Paint_setColorFilter(self->paint, self->tint);
    Paint_setAlpha(self->paint, a);
    Canvas_drawBitmapRect(self->canvas, font->bitmap, src, dst, self->paint);
}

/* completo: 0 TODO */
AccentCombo * BitmapTextRenderer_getAccentCombo(BitmapTextRenderer *self, uint16_t c) {
    switch (c) {
    case 0xe1:
        return AccentCombo_new('a', 0xb4, 0.30f);
    case 0xc1:
        return AccentCombo_new('A', 0xb4, 0.30f);
    case 0xe0:
        return AccentCombo_new('a', '`', 0.30f);
    case 0xc0:
        return AccentCombo_new('A', '`', 0.30f);
    case 0xe2:
        return AccentCombo_new('a', '^', 0.35f);
    case 0xc2:
        return AccentCombo_new('A', '^', 0.35f);
    case 0xe3:
        return AccentCombo_new('a', '~', 0.30f);
    case 0xc3:
        return AccentCombo_new('A', '~', 0.30f);
    case 0xe4:
        return AccentCombo_new('a', 0xa8, 0.30f);
    case 0xc4:
        return AccentCombo_new('A', 0xa8, 0.30f);
    case 0xe9:
        return AccentCombo_new('e', 0xb4, 0.30f);
    case 0xc9:
        return AccentCombo_new('E', 0xb4, 0.30f);
    case 0xe8:
        return AccentCombo_new('e', '`', 0.30f);
    case 0xc8:
        return AccentCombo_new('E', '`', 0.30f);
    case 0xea:
        return AccentCombo_new('e', '^', 0.35f);
    case 0xca:
        return AccentCombo_new('E', '^', 0.35f);
    case 0xeb:
        return AccentCombo_new('e', 0xa8, 0.30f);
    case 0xcb:
        return AccentCombo_new('E', 0xa8, 0.30f);
    case 0xed:
        return AccentCombo_new('i', 0xb4, 0.20f);
    case 0xcd:
        return AccentCombo_new('I', 0xb4, 0.20f);
    case 0xec:
        return AccentCombo_new('i', '`', 0.20f);
    case 0xcc:
        return AccentCombo_new('I', '`', 0.20f);
    case 0xee:
        return AccentCombo_new('i', '^', 0.25f);
    case 0xce:
        return AccentCombo_new('I', '^', 0.25f);
    case 0xef:
        return AccentCombo_new('i', 0xa8, 0.20f);
    case 0xcf:
        return AccentCombo_new('I', 0xa8, 0.20f);
    case 0xf3:
        return AccentCombo_new('o', 0xb4, 0.30f);
    case 0xd3:
        return AccentCombo_new('O', 0xb4, 0.30f);
    case 0xf2:
        return AccentCombo_new('o', '`', 0.30f);
    case 0xd2:
        return AccentCombo_new('O', '`', 0.30f);
    case 0xf4:
        return AccentCombo_new('o', '^', 0.35f);
    case 0xd4:
        return AccentCombo_new('O', '^', 0.35f);
    case 0xf5:
        return AccentCombo_new('o', '~', 0.30f);
    case 0xd5:
        return AccentCombo_new('O', '~', 0.30f);
    case 0xf6:
        return AccentCombo_new('o', 0xa8, 0.30f);
    case 0xd6:
        return AccentCombo_new('O', 0xa8, 0.30f);
    case 0xfa:
        return AccentCombo_new('u', 0xb4, 0.30f);
    case 0xda:
        return AccentCombo_new('U', 0xb4, 0.30f);
    case 0xf9:
        return AccentCombo_new('u', '`', 0.30f);
    case 0xd9:
        return AccentCombo_new('U', '`', 0.30f);
    case 0xfb:
        return AccentCombo_new('u', '^', 0.35f);
    case 0xdb:
        return AccentCombo_new('U', '^', 0.35f);
    case 0xfc:
        return AccentCombo_new('u', 0xa8, 0.30f);
    case 0xdc:
        return AccentCombo_new('U', 0xa8, 0.30f);
    case 0xfd:
        return AccentCombo_new('y', 0xb4, 0.25f);
    case 0xdd:
        return AccentCombo_new('Y', 0xb4, 0.25f);
    case 0xff:
        return AccentCombo_new('y', 0xa8, 0.25f);
    case 0x178:
        return AccentCombo_new('Y', 0xa8, 0.25f);
    case 0xc7:
        return AccentCombo_new('C', 0xb8, (-0.20f));
    case 0xe7:
        return AccentCombo_new('c', 0xb8, (-0.20f));
    }
    return NULL;
}

void BitmapTextRenderer__clinit(void) {
    BitmapTextRenderer_TAG = "BitmapTextRenderer";
}

