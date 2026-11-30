bool AndroidGLTexture_initVideo(AndroidGLTexture *self, GL10 * gl, int8_t * bArr, int32_t offset, int32_t length, int32_t kind, bool smooth) {
    if ((!AndroidGLTexture_isVideoSupported())) {
        {
        Log_w(AndroidGLTexture_TAG, J2C_concat(J2C_concat("video (", FormatDetector_name(kind)), ") exige API 14+, ignorado"));
        return false;
        }
    }
    /* J2C_REVIEW: try/catch aproximado */
    if ((self->tex == NULL)) {
        (self->tex = J2C_NEWARR(int32_t, 1));
    }
    glGenTextures(1, (GLuint *)self->tex);
    File * cache = ((Utility_activ != NULL) ? Context_getCacheDir(Utility_activ) : NULL);
    VideoTexture * v = VideoTexture_open(cache, bArr, offset, length, FormatDetector_extension(kind), self->tex[0], smooth);
    if ((v == NULL)) {
        {
        glDeleteTextures(1, (const GLuint *)self->tex);
        (self->tex[0] = 0);
        return false;
        }
    }
    (self->video = v);
    (self->width = VideoTexture_getWidth(v));
    (self->height = VideoTexture_getHeight(v));
    (self->isSmooth = smooth);
    (self->isVideo = true);
    (self->textureCreated = true);
    if ((Utility_GIFtex != NULL)) {
        J2CList_add(Utility_GIFtex, (void *)(self));
    }
    return true;
    J2C_TODO("try/catch não traduzido", "Throwable");
}
