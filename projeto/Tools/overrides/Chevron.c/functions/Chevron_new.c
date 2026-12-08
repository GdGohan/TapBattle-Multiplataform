Chevron *Chevron_new(Context * c, bool right) {
    Chevron *self = (Chevron *)J2C_OBJECT_CALLOC(1, sizeof(Chevron));
    if (!self) return NULL;
    self->__cls = Chevron_CLSID;
    ui_custom_register(self, (UiCustomDraw)Chevron_onDraw);   /* extends View: View customizado */
    self->glow = Paint_new(Paint_ANTI_ALIAS_FLAG);
    self->core = Paint_new(Paint_ANTI_ALIAS_FLAG);
    Chevron___init(self, c, right);
    return self;
}
