void Graphics2D_translate(Graphics2D *self, GL10 * gl, int32_t x, int32_t y, int32_t z) {
    if ((((self->_translate[0] != x) || (self->_translate[1] != y)) || (self->_translate[2] != z))) {
        {
        Graphics2D_flash(self, gl);
        (self->_translate[0] = x);
        (self->_translate[1] = y);
        (self->_translate[2] = z);
        if (self->_fixed) {
            {
            GL10_glPushMatrix();
            GL10_glTranslatef(x, y, z);
            }
        } else {
            {
            Graphics2D_matrixPush(self);
            GLMatrix_translateM(self->_currentModelMatrix, 0, (float)x, (float)y, 0.0f);
            }
        }
        (self->_pushMatrix++);
        }
    }
}
