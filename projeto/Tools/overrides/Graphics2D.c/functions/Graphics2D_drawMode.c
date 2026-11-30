void Graphics2D_drawMode(Graphics2D *self, GL10 * gl, int32_t mode) {
    if ((self->iDrawMode != mode)) {
        {
        Graphics2D_flash(self, gl);
        if ((self->iDrawMode == Graphics2D_DRAW_MODE_SUB)) {
            {
            (self->iDrawMode = mode);
            }
        } else {
            {
            (self->iDrawMode = mode);
            }
        }
        switch (mode) {
        case 0:
            (self->blendSrc = GL_SRC_ALPHA);
            (self->blendDst = GL_ONE_MINUS_SRC_ALPHA);
            Graphics2D_blendFunc(self, gl, self->blendSrc, self->blendDst);
            break;
        case 1:
            (self->blendSrc = GL_SRC_ALPHA);
            (self->blendDst = GL_ONE);
            Graphics2D_blendFunc(self, gl, self->blendSrc, self->blendDst);
            break;
        case 3:
            (self->blendSrc = GL_ONE);
            (self->blendDst = GL_ONE_MINUS_SRC_ALPHA);
            Graphics2D_blendFunc(self, gl, self->blendSrc, self->blendDst);
            break;
        }
        }
    }
}
