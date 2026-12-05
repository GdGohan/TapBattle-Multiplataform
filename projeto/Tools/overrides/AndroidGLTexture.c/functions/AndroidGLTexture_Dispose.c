void AndroidGLTexture_Dispose(AndroidGLTexture *self, GL10 * gl10) {
    AndroidGLTexture_releaseVideo(self, true);
    if (self->decoder != NULL) {                              /* quadros do GIF: o port em C nao tem coletor de lixo */
        for (int i = 0; i < J2CList_size(self->decoder->frames); i++) Bitmap_destroy((Bitmap *)J2CList_get(self->decoder->frames, i));
        J2CList_clear(self->decoder->frames);
        self->decoder = NULL;
    }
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
