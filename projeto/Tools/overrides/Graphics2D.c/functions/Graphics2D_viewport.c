void Graphics2D_viewport(Graphics2D *self, GL10 * gl, int32_t x, int32_t y, int32_t width, int32_t height) {
    if (((((self->_viewport[0] != x) || (self->_viewport[1] != y)) || (self->_viewport[2] != width)) || (self->_viewport[3] != height))) {
        {
        Graphics2D_flash(self, gl);
        (self->_viewport[0] = x);
        (self->_viewport[1] = y);
        (self->_viewport[2] = width);
        (self->_viewport[3] = height);
        if (self->_fixed) {
            {
            glViewport(x, y, width, height);
            Graphics2D_applyFixedOrtho(self, gl);
            return;
            }
        }
        glViewport(x, y, width, height);
        }
    }
}
