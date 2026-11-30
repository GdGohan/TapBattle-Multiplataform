void Graphics2D_rebind(Graphics2D *self) {
    if ((self->_program != 0)) {
        {
        glUseProgram(self->_program);
        }
    }
}
