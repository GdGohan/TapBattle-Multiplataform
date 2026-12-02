void Graphics2D_flashFixed(Graphics2D *self, GL10 * gl) {
    /* Java: _vertexBuffer[0].put(_vertex[0]); position(0). Sem isto todos os vertices ficavam em 0. */
    ShortBuffer_positionSet(self->_vertexBuffer[0], 0);
    ShortBuffer_putArray(self->_vertexBuffer[0], self->_vertex[0]);
    ShortBuffer_positionSet(self->_vertexBuffer[0], 0);
    ByteBuffer_clear(self->_indexBuffer);
    ByteBuffer_putBuf(self->_indexBuffer, (const uint8_t *)self->_vertexindex, 0, self->iIndexCount);
    ByteBuffer_positionSet(self->_indexBuffer, 0);
    GL10_glEnableClientState(32884);
    GL10_glVertexPointer(2, GL_SHORT, 0, self->_vertexBuffer[0]->d);
    switch (self->iPrimitiveType) {
    case 1:
        FloatBuffer_positionSet(self->_colorBuffer[0], 0);
        FloatBuffer_putArray(self->_colorBuffer[0], self->_color[0]);
        FloatBuffer_positionSet(self->_colorBuffer[0], 0);
        glDisable(GL_TEXTURE_2D);
        GL10_glDisableClientState(32888);
        GL10_glEnableClientState(32886);
        GL10_glColorPointer(4, GL_FLOAT, 0, self->_colorBuffer[0]->d);
        GL10_glDrawElements(GL_TRIANGLES, self->iIndexCount, GL_UNSIGNED_BYTE, self->_indexBuffer->d);
        break;
    case 3:
        FloatBuffer_positionSet(self->_coordBuffer[0], 0);
        FloatBuffer_putArray(self->_coordBuffer[0], self->_coord[0]);
        FloatBuffer_positionSet(self->_coordBuffer[0], 0);
        glEnable(GL_TEXTURE_2D);
        GL10_glDisableClientState(32886);
        GL10_glEnableClientState(32888);
        glBindTexture(GL_TEXTURE_2D, (GLuint)(self->iBindID > 0 ? self->iBindID : 0));
        GL10_glTexCoordPointer(2, GL_FLOAT, 0, self->_coordBuffer[0]->d);
        GL10_glDrawElements(GL_TRIANGLES, self->iIndexCount, GL_UNSIGNED_BYTE, self->_indexBuffer->d);
        break;
    }
}
