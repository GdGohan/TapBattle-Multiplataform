/* j2c v4: StringTexture */
#include "j2c_all.h"

const char * StringTexture_TAG;
Typeface * StringTexture_vf;
float * StringTexture_era;
int32_t StringTexture_cacheMode;
int64_t StringTexture_cacheStamp;
Typeface * StringTexture_cacheFace;
J2CList * StringTexture_cacheList;
void StringTexture___init(StringTexture *self) {
    if (!self) return;
    (self->tex = J2C_NEWARR(int32_t, 1));
    (self->tex[0] = 0);
    StringTexture_loadFont(self);
    StringTexture_CreateBitmap(self, 512, 512);
}

StringTexture *StringTexture_new(void) {
    StringTexture *self = (StringTexture *)J2C_OBJECT_CALLOC(1, sizeof(StringTexture));
    if (!self) return NULL;
    self->__cls = StringTexture_CLSID;
    self->_base = NULL;
    self->ypos = 0;
    self->drawCount = 0;
    self->bFirstFlash = false;
    self->canvas = Canvas_new(NULL);
    self->paint = (Paint *)J2C_OBJECT_CALLOC(1, sizeof(Paint));
    if (self->paint != NULL) Paint_init(self->paint, Paint_ANTI_ALIAS_FLAG);
    self->renderer = NULL;
    self->newfont = false;
    self->face = NULL;
    StringTexture___init(self);
    return self;
}

/* completo: 0 TODO */
J2CList * StringTexture_loadBitmapFonts(int32_t count, bool fromAssets) {
    J2CList * list = J2CList_new();
    for (int32_t i = 0; (i < count); (i++)) {
        {
        const char * path = Utility_Font__1(i);
        if (((path == NULL) || (Str_len(path) == 0))) {
            continue;
        }
        Bitmap * volatile bmp = NULL;
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                if (fromAssets) {
                    {
                    InputStream * is = AssetManager_openIS(Context_getAssets(Utility_activ), path);
                    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                    (bmp = BitmapFactory_decodeStream(is, NULL));
                    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                    InputStream_close(is);
                    }
                } else {
                    {
                    (bmp = BitmapFactory_decodeFile(File_getAbsolutePath(AndroidData_getFile(Utility_activ, path)), NULL));
                    }
                }
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                    void * e = j2c_te1;
                    (void)e;
                    Log_e(StringTexture_TAG, J2C_concat(J2C_concat(J2C_concat("font ", path), ": "), J2C_ex_toString(e)));
                }
            }
        }
        if ((bmp == NULL)) {
            continue;
        }
        const char * chars = Utility_getStringFromFile("Config/Font.sav", "CHARACTERS:", i);
        int32_t w = Utility_FontValues(0, i);
        int32_t h = Utility_FontValues(1, i);
        int32_t c = Utility_FontValues(2, i);
        if (((((Str_len(chars) == 0) || (w <= 0)) || (h <= 0)) || (c <= 0))) {
            continue;
        }
        J2CList_add(list, (void *)(BitmapFont_new(bmp, chars, w, h, c)));
        }
    }
    return list;
}

/* parcial: 1 TODO */
void StringTexture_loadFont(StringTexture *self) {
    J2CList * list = NULL;
    Typeface * f = NULL;
    /* J2C_REVIEW: try/catch aproximado */
    int32_t count = Utility_getFonts();
    int32_t mode = Utility_Font__0();
    int64_t stamp = File_lastModified(AndroidData_getFile(Utility_activ, "Config/Font.sav"));
    if (((mode != StringTexture_cacheMode) || (stamp != StringTexture_cacheStamp))) {
        {
        Typeface * nf = NULL;
        J2CList * nl = NULL;
        /* J2C_REVIEW: try/catch aproximado */
        switch (mode) {
        case 1:
            (nf = Typeface_createFromFile(AndroidData_getFile(Utility_activ, Utility_Font__1(0))));
            break;
        case 2:
            (nl = StringTexture_loadBitmapFonts(count, false));
            break;
        case 3:
            (nf = Typeface_create(Typeface_MONOSPACE, Typeface_NORMAL));
            break;
        case 4:
            (nl = StringTexture_loadBitmapFonts(count, true));
            break;
        default:
            break;
        }
        J2C_TODO("try/catch não traduzido", "Throwable");
        if (((nl != NULL) && (J2CList_size(nl) == 0))) {
            (nl = NULL);
        }
        (StringTexture_cacheMode = mode);
        (StringTexture_cacheStamp = stamp);
        (StringTexture_cacheFace = nf);
        (StringTexture_cacheList = nl);
        }
    }
    (f = StringTexture_cacheFace);
    (list = StringTexture_cacheList);
    J2C_TODO("try/catch não traduzido", "Throwable");
    (self->face = f);
    if ((list != NULL)) {
        {
        (self->renderer = BitmapTextRenderer_new(self->canvas, list));
        (self->newfont = true);
        }
    } else {
        {
        (self->renderer = NULL);
        (self->newfont = false);
        }
    }
}

/* completo: 0 TODO */
bool StringTexture_CreateBitmap(StringTexture *self, int32_t i, int32_t i2) {
    /* J2C_REVIEW: try/catch aproximado */
    if ((self->_base != NULL)) {
        {
        Bitmap_recycle(self->_base);
        }
    }
    (self->_base = Bitmap_createBitmap(i, i2, Bitmap_Config_ARGB_8888));
    if ((self->_base != NULL)) {
        {
        (self->canvas = Canvas_new(self->_base));
        (self->paint = (Paint *)J2C_OBJECT_CALLOC(1, sizeof(Paint)));
        if (self->paint != NULL) Paint_init(self->paint, Paint_ANTI_ALIAS_FLAG);
        if ((self->face != NULL)) {
            Paint_setTypeface(self->paint, self->face);
        }
        if ((self->renderer != NULL)) {
            BitmapTextRenderer_setCanvas(self->renderer, self->canvas);
        }
        return true;
        }
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
    return false;
}

/* completo: 0 TODO */
void StringTexture_Dispose(StringTexture *self, GL10 * gl10) {
    /* J2C_REVIEW: try/catch aproximado */
    if ((self->tex[0] != 0)) {
        {
        GL10 * g = AndroidGLTexture_glFor(gl10);
        if ((g != NULL)) {
            glDeleteTextures(1, (const GLuint *)self->tex);
        }
        }
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
    (self->tex[0] = 0);
    if ((self->_base != NULL)) {
        {
        Bitmap_recycle(self->_base);
        (self->_base = NULL);
        }
    }
    (self->bFirstFlash = false);
}

/* completo: 0 TODO */
void StringTexture_invalidateGL(StringTexture *self) {
    (self->tex[0] = 0);
    (self->bFirstFlash = false);
}

/* completo: 0 TODO */
int32_t StringTexture_GetHeight(StringTexture *self) {
    if ((self->_base != NULL)) {
        {
        return Bitmap_getHeight(self->_base);
        }
    }
    return 0;
}

/* completo: 0 TODO */
int32_t StringTexture_GetImage(StringTexture *self) {
    return self->tex[0];
}

/* completo: 0 TODO */
int32_t StringTexture_GetWidth(StringTexture *self) {
    if ((self->_base != NULL)) {
        {
        return Bitmap_getWidth(self->_base);
        }
    }
    return 0;
}

/* completo: 0 TODO */
void StringTexture_clear(StringTexture *self) {
    if ((self->_base != NULL)) {
        {
        Bitmap_eraseColor(self->_base, 0);
        }
    }
    (self->ypos = 0);
    (self->drawCount = 0);
}

/* completo: 0 TODO */
float StringTexture_textWidth(StringTexture *self, const char * str, int32_t size) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if ((self->ypos >= 512)) {
        {
        return 0.0f;
        }
    }
    if ((self->newfont && BitmapTextRenderer_canRender(self->renderer, str))) {
        {
        return BitmapTextRenderer_textWidth(self->renderer, str, size);
        }
    }
    Paint_setTextSize(self->paint, size);
    Paint_getTextWidthsRange(self->paint, str, 0, Str_len(str), StringTexture_era);
    float f = 0.0f;
    for (int32_t i = 0; (i < Str_len(str)); (i++)) {
        {
        (f += StringTexture_era[i]);
        }
    }
    return f;
}

/* parcial: 2 TODO */
RectF * StringTexture_drawString(StringTexture *self, const char * str, int32_t size, int32_t r, int32_t g, int32_t b, int32_t a) {
    RectF * rectF = (RectF *)J2C_OBJECT_CALLOC(1, sizeof(RectF));
    if (rectF == NULL) return NULL;
    if ((self->ypos >= 512)) {
        {
        return NULL;
        }
    }
    if ((self->newfont && BitmapTextRenderer_canRender(self->renderer, str))) {
        {
        BitmapTextRenderer_setY(self->renderer, self->ypos);
        RectF * bmpRect = BitmapTextRenderer_drawString(self->renderer, str, size, r, g, b, a);
        float width = BitmapTextRenderer_textWidth(self->renderer, str, size);
        float height = (bmpRect != NULL) ? RectF_height(bmpRect) : Paint_getFontMetrics(self->paint, NULL);
        RectF_set(rectF, 0.0f, self->ypos, width, self->ypos + height);
        (self->ypos += height);
        (self->drawCount++);
        return rectF;
        }
    }
    Paint_setTextSize(self->paint, size);
    Paint_setAntiAlias(self->paint, true);
    Paint_setARGB(self->paint, a, r, g, b);
    Paint_setStyle(self->paint, Paint_Style_FILL);
    Paint_FontMetrics * fontMetrics = (Paint_FontMetrics *)Paint_getFontMetricsObject(self->paint);
    int32_t ceilTop = (int32_t)ceil(fontMetrics ? fontMetrics->top : -12.0f);
    int32_t ceilBottom = (int32_t)ceil(fontMetrics ? fontMetrics->bottom : 4.0f);
    Canvas_drawText(self->canvas, str, 0.0f, (self->ypos - ceilTop), self->paint);
    float f = 0.0f;
    float * widths = J2C_NEWARR(float, Str_len(str));
    Paint_getTextWidths(self->paint, str, widths);
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(widths); j2c_iNone++) {
        float w = widths[j2c_iNone];
        {
        (f += w);
        }
    }
    RectF_set(rectF, 0.0f, self->ypos, f, self->ypos + fabsf((float)ceilTop) + fabsf((float)ceilBottom));
    (self->ypos += (fabs(ceilTop) + fabs(ceilBottom)));
    (self->drawCount++);
    return rectF;
}

/* parcial: 2 TODO */
void StringTexture_flash(StringTexture *self, GL10 * gl10) {
    if ((self->_base == NULL)) {
        {
        return;
        }
    }
    GL10 * g = AndroidGLTexture_glFor(gl10);
    if ((g == NULL)) {
        return;
    }
    if (self->bFirstFlash) {
        {
        if ((self->drawCount > 0)) {
            {
            Graphics2D_flash(Graphics2D_getInstance(), gl10);
            glActiveTexture(0x84C0);
            glBindTexture(GL_TEXTURE_2D, (GLuint)self->tex[0]);
            GLUtils_texImage2D(GL_TEXTURE_2D, 0, self->_base, 0);
            }
        }
        (self->drawCount = 0);
        return;
        }
    }
    StringTexture_clear(self);
    if (self->tex[0] == 0) glGenTextures(1, (GLuint *)self->tex);
    glBindTexture(GL_TEXTURE_2D, (GLuint)self->tex[0]);
    GLUtils_texImage2D(GL_TEXTURE_2D, 0, self->_base, 0);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    (self->bFirstFlash = true);
}

void StringTexture__clinit(void) {
    StringTexture_TAG = "StringTexture";
    StringTexture_vf = Typeface_create(Typeface_MONOSPACE, Typeface_NORMAL);
    StringTexture_era = J2C_NEWARR(float, 1024);
    StringTexture_cacheMode = (-1);
    StringTexture_cacheStamp = (-1LL);
    StringTexture_cacheFace = NULL;
    StringTexture_cacheList = NULL;
}

