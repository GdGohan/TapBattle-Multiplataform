void StringTexture_flash(StringTexture *self, GL10 * gl10) {
    if ((self->_base == NULL)) {
        {
        return;
        }
    }
    GL10 * g = AndroidGLTexture_glFor(gl10);
    if ((g == NULL)) {
        return;
    }
    if (self->bFirstFlash) {
        {
        if ((self->drawCount > 0)) {
            {
            Graphics2D_flash(Graphics2D_getInstance(), gl10);
            glActiveTexture(0x84C0);
            glBindTexture(GL_TEXTURE_2D, (GLuint)self->tex[0]);
            GLUtils_texImage2D(GL_TEXTURE_2D, 0, self->_base, 0);
            }
        }
        (self->drawCount = 0);
        return;
        }
    }
    StringTexture_clear(self);
    if (self->tex[0] == 0) glGenTextures(1, (GLuint *)self->tex);
    glBindTexture(GL_TEXTURE_2D, (GLuint)self->tex[0]);
    GLUtils_texImage2D(GL_TEXTURE_2D, 0, self->_base, 0);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    (self->bFirstFlash = true);
}
