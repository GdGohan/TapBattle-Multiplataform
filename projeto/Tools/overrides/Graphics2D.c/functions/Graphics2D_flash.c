/* Envia o lote acumulado ao backend GLES emulado do PSP. */
void Graphics2D_flash(Graphics2D *self, GL10 * gl) {
    (void)gl;
    if ((self == NULL) || (self->iVertexCount <= 0)) {
        if (self) self->iVertexCount = 0;
        return;
    }
    (self->iFlashCount++);
    if (self->_fixed) {
        Graphics2D_flashFixed(self, gl);
        self->iIndexCount = self->iIndexPos = self->iVertexCount = self->iCoordCount = self->iColorCount = 0;
        return;
    }
    Graphics2D_uploadMVP(self);
    /* Java: copia vertices, indices, cores e UVs do lote para os buffers antes do draw. */
    ShortBuffer_positionSet(self->_vertexBuffer[0], 0);
    ShortBuffer_putArray(self->_vertexBuffer[0], self->_vertex[0]);
    ShortBuffer_positionSet(self->_vertexBuffer[0], 0);
    ByteBuffer_clear(self->_indexBuffer);
    ByteBuffer_putBuf(self->_indexBuffer, (const uint8_t *)self->_vertexindex, 0, self->iIndexCount);
    if (self->_aPosition >= 0 && self->_vertexBuffer[0] != NULL) {
        glEnableVertexAttribArray((GLuint)self->_aPosition);
        glVertexAttribPointer((GLuint)self->_aPosition, 2, GL_SHORT, GL_FALSE, 0, self->_vertexBuffer[0]->d);
    }
    ByteBuffer_positionSet(self->_indexBuffer, 0);
    if (self->iPrimitiveType == 1) {
        FloatBuffer_positionSet(self->_colorBuffer[0], 0);
        FloatBuffer_putArray(self->_colorBuffer[0], self->_color[0]);
        FloatBuffer_positionSet(self->_colorBuffer[0], 0);
        if (self->_aColor >= 0) {
            glEnableVertexAttribArray((GLuint)self->_aColor);
            glVertexAttribPointer((GLuint)self->_aColor, 4, GL_FLOAT, GL_FALSE, 0, self->_colorBuffer[0]->d);
        }
        glUniform1f(self->_uUseTexture, 0.0f);
    } else if (self->iPrimitiveType == 3) {
        FloatBuffer_positionSet(self->_coordBuffer[0], 0);
        FloatBuffer_putArray(self->_coordBuffer[0], self->_coord[0]);
        FloatBuffer_positionSet(self->_coordBuffer[0], 0);
        if (self->_aTexCoord >= 0) {
            glEnableVertexAttribArray((GLuint)self->_aTexCoord);
            glVertexAttribPointer((GLuint)self->_aTexCoord, 2, GL_FLOAT, GL_FALSE, 0, self->_coordBuffer[0]->d);
        }
        glUniform1f(self->_uUseTexture, 1.0f);
        glActiveTexture(0x84C0);
        glBindTexture(GL_TEXTURE_2D, (GLuint)(self->iBindID > 0 ? self->iBindID : 0));
    }
    glDrawElements(GL_TRIANGLES, self->iIndexCount, GL_UNSIGNED_BYTE, self->_indexBuffer->d);
    if (self->_aPosition >= 0) glDisableVertexAttribArray((GLuint)self->_aPosition);
    if (self->_aColor >= 0) glDisableVertexAttribArray((GLuint)self->_aColor);
    if (self->_aTexCoord >= 0) glDisableVertexAttribArray((GLuint)self->_aTexCoord);
    self->iIndexCount = self->iIndexPos = self->iVertexCount = self->iCoordCount = self->iColorCount = 0;
}
