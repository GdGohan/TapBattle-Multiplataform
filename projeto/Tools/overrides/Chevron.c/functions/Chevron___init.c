void Chevron___init(Chevron *self, Context * c, bool right) {
    if (!self) return;
    0;
    (self->right = right);
    Paint_setColor(self->glow, 0x6639FF14);
    Paint_setStyle(self->glow, Paint_Style_STROKE);
    Paint_setStrokeJoin(self->glow, Paint_Join_MITER);
    Paint_setStrokeWidth(self->glow, MenuKit_dp(c, 11.0f));
    Paint_setColor(self->core, MenuKit_GREEN);
    Paint_setStyle(self->core, Paint_Style_STROKE);
    Paint_setStrokeJoin(self->core, Paint_Join_MITER);
    Paint_setStrokeWidth(self->core, MenuKit_dp(c, 5.0f));
}
