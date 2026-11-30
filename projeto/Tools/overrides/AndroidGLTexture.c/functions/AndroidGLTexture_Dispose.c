void AndroidGLTexture_Dispose(AndroidGLTexture *self, GL10 * gl10) {
    AndroidGLTexture_releaseVideo(self, true);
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
    (self->width = 0);
    (self->height = 0);
    (self->isGif = false);
    (self->isApng = false);
    (self->isVideo = false);
    (self->textureCreated = false);
}
