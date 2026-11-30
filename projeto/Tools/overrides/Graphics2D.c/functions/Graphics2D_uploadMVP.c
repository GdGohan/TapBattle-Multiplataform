void Graphics2D_uploadMVP(Graphics2D *self) {
    GLMatrix_multiplyMM(self->_mvpMatrix, 0, self->_orthoMatrix, 0, self->_currentModelMatrix, 0);
    if (self->_uMvpMatrix >= 0) glUniformMatrix4fv(self->_uMvpMatrix, 1, GL_FALSE, self->_mvpMatrix);
}
