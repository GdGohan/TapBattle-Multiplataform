void Graphics2D_blendFunc(Graphics2D *self, GL10 * gl, int32_t src, int32_t dst) {
    if (self->_fixed) {
        glBlendFunc(self->blendSrc, self->blendDst);
    } else {
        glBlendFunc((GLenum)src, (GLenum)dst);
    }
}
