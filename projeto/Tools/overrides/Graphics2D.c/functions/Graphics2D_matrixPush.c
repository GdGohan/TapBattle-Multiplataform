void Graphics2D_matrixPush(Graphics2D *self) {
    if ((self->_matrixStackPtr < Graphics2D_MATRIX_STACK_DEPTH)) {
        J2C_arraycopy(self->_currentModelMatrix, 0, self->_matrixStack[self->_matrixStackPtr], 0, 16, sizeof(float));
        self->_matrixStackPtr++;
    }
}
