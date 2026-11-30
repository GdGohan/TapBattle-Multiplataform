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
