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
