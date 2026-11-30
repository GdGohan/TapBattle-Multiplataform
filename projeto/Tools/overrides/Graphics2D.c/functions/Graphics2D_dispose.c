void Graphics2D_dispose(Graphics2D *self) {
    if ((self->_program != 0)) {
        {
        glDeleteProgram(self->_program);
        (self->_program = 0);
        }
    }
    if ((self->_vertexBuffer != NULL)) {
        {
        for (int32_t i = 0; (i < Graphics2D_BUFFER_PLAN_MAX); (i++)) {
            {
            (self->_vertexBuffer[i] = NULL);
            (self->_coordBuffer[i] = NULL);
            (self->_colorBuffer[i] = NULL);
            }
        }
        }
    }
    (self->_vertex = NULL);
    (self->_vertexBuffer = NULL);
    (self->_coord = NULL);
    (self->_coordBuffer = NULL);
    (self->_color = NULL);
    (self->_colorBuffer = NULL);
    (self->_vertexWork = NULL);
    (self->_scal = NULL);
    (self->_translate = NULL);
    (self->_viewport = NULL);
    (Graphics2D_Instance = NULL);
    (self->_Init = false);
}
