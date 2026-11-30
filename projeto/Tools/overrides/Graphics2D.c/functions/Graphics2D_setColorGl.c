void Graphics2D_setColorGl(Graphics2D *self, GL10 * gl, int32_t r, int32_t g, int32_t b, int32_t a) {
    if (((((self->iGlRed != r) || (self->iGlGreen != g)) || (self->iGlBlue != b)) || (self->iGlAlpha != a))) {
        {
        Graphics2D_flash(self, gl);
        if (self->_fixed) {
            {
            GL10_glColor4f((r / 255.0f), (g / 255.0f), (b / 255.0f), (a / 255.0f));
            }
        } else {
            {
            glUniform4f(self->_uGlColor, r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f);
            }
        }
        (self->iGlRed = r);
        (self->iGlGreen = g);
        (self->iGlBlue = b);
        (self->iGlAlpha = a);
        }
    }
}
