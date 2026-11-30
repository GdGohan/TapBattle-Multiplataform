void Graphics2D_setMatrix(Graphics2D *self, GL10 * gl, int32_t sx, int32_t sy, int32_t sz, int32_t x, int32_t y, int32_t z) {
    if (((((((self->_scal[0] != sx) || (self->_scal[1] != sy)) || (self->_scal[2] != sz)) || (self->_translate[0] != x)) || (self->_translate[1] != y)) || (self->_translate[2] != z))) {
        {
        Graphics2D_flash(self, gl);
        (self->_translate[0] = x);
        (self->_translate[1] = y);
        (self->_translate[2] = z);
        (self->_scal[0] = sx);
        (self->_scal[1] = sy);
        (self->_scal[2] = sz);
        if (self->_fixed) {
            {
            GL10_glPushMatrix();
            GL10_glTranslatef(x, y, z);
            GL10_glScalef((sx / 100.0f), (sy / 100.0f), (sz / 100.0f));
            }
        } else {
            {
            Graphics2D_matrixPush(self);
            GLMatrix_translateM(self->_currentModelMatrix, 0, (float)x, (float)y, (float)z);
            GLMatrix_scaleM(self->_currentModelMatrix, 0, sx / 100.0f, sy / 100.0f, sz / 100.0f);
            }
        }
        (self->_pushMatrix++);
        }
    }
}
