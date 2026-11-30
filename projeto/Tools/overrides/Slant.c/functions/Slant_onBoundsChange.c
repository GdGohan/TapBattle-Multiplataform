void Slant_onBoundsChange(Slant *self, Rect * b) {
    Paint_setShader(self->fill, LinearGradient_new(0, J2C_TODO("campo de objeto externo", "Rect.top"), 0, J2C_TODO("campo de objeto externo", "Rect.bottom"), self->top, self->bottom, J2C_TODO("campo de objeto sem tipo", "CLAMP")));
    float in = ((self->strokePx > 0.0f) ? (self->strokePx * 2.0f) : 0.0f);
    float l = (J2C_TODO("campo de objeto externo", "Rect.left") + in);
    float t = (J2C_TODO("campo de objeto externo", "Rect.top") + in);
    float r = ((intptr_t)(J2C_TODO("campo de objeto externo", "Rect.right")) - (intptr_t)(in));
    float bt = ((intptr_t)(J2C_TODO("campo de objeto externo", "Rect.bottom")) - (intptr_t)(in));
    float h = (bt - t);
    float c = fmin(self->cut, ((r - l) / 3.0f));
    Path_reset(self->path);
    if ((h <= (self->cut * 3.2f))) {
        {
        float mid = ((t + bt) / 2.0f);
        Path_moveTo(self->path, (l + c), t);
        Path_lineTo(self->path, (r - c), t);
        Path_lineTo(self->path, r, mid);
        Path_lineTo(self->path, (r - c), bt);
        Path_lineTo(self->path, (l + c), bt);
        Path_lineTo(self->path, l, mid);
        }
    } else {
        {
        Path_moveTo(self->path, (l + c), t);
        Path_lineTo(self->path, (r - c), t);
        Path_lineTo(self->path, r, (t + c));
        Path_lineTo(self->path, r, (bt - c));
        Path_lineTo(self->path, (r - c), bt);
        Path_lineTo(self->path, (l + c), bt);
        Path_lineTo(self->path, l, (bt - c));
        Path_lineTo(self->path, l, (t + c));
        }
    }
    Path_close(self->path);
}
