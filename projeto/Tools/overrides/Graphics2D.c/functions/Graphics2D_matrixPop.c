void Graphics2D_matrixPop(Graphics2D *self) {
    if ((self->_matrixStackPtr > 0)) {
        self->_matrixStackPtr--;
        J2C_arraycopy(self->_matrixStack[self->_matrixStackPtr], 0, self->_currentModelMatrix, 0, 16, sizeof(float));
    }
}
