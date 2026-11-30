void StringTexture_Dispose(StringTexture *self, GL10 * gl10) {
    /* J2C_REVIEW: try/catch aproximado */
    if ((self->tex[0] != 0)) {
        {
        GL10 * g = AndroidGLTexture_glFor(gl10);
        if ((g != NULL)) {
            glDeleteTextures(1, (const GLuint *)self->tex);
        }
        }
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
    (self->tex[0] = 0);
    if ((self->_base != NULL)) {
        {
        Bitmap_recycle(self->_base);
        (self->_base = NULL);
        }
    }
    (self->bFirstFlash = false);
}
