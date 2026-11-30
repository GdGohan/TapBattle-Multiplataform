void Graphics2D_scal(Graphics2D *self, GL10 * gl, int32_t sx, int32_t sy, int32_t sz) {
    if ((((self->_scal[0] != sx) || (self->_scal[1] != sy)) || (self->_scal[2] != sz))) {
        {
        Graphics2D_flash(self, gl);
        (self->_scal[0] = sx);
        (self->_scal[1] = sy);
        (self->_scal[2] = sz);
        if (self->_fixed) {
            {
            GL10_glPushMatrix();
            GL10_glScalef((sx / 100.0f), (sy / 100.0f), (sz / 100.0f));
            }
        } else {
            {
            Graphics2D_matrixPush(self);
            GLMatrix_scaleM(self->_currentModelMatrix, 0, sx / 100.0f, sy / 100.0f, sz / 100.0f);
            }
        }
        (self->_pushMatrix++);
        }
    }
}
