void Graphics2D_clear(Graphics2D *self, GL10 * gl) {
    if (self->_fixed) {
        {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        }
    } else {
        {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        }
    }
    (self->iBindID = (-1));
    (self->iPrimitiveType = (-1));
    (self->iIndexCount = 0);
    (self->iIndexPos = 0);
    (self->iVertexCount = 0);
    (self->iCoordCount = 0);
    (self->iColorCount = 0);
}
