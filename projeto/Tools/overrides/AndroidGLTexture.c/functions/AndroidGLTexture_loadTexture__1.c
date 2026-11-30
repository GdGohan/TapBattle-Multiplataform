bool AndroidGLTexture_loadTexture__1(AndroidGLTexture *self, GL10 * gl10, Bitmap * bitmap, bool smooth) {
    if ((bitmap == NULL)) {
        return false;
    }
    (self->width = Bitmap_getWidth(bitmap));
    (self->height = Bitmap_getHeight(bitmap));
    GL10 * g = AndroidGLTexture_glFor(gl10);
    if ((g == NULL)) {
        {
        Log_e(AndroidGLTexture_TAG, "loadTexture: sem GL disponivel");
        return false;
        }
    }
    /* J2C_REVIEW: try/catch aproximado */
    glGenTextures(1, (GLuint *)self->tex);
    glBindTexture(GL_TEXTURE_2D, (GLuint)self->tex[0]);
    float filter = (smooth ? 9729 : 9728);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, smooth ? GL_LINEAR : GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, smooth ? GL_LINEAR : GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    GLUtils_texImage2D(3553, 0, bitmap, 0);
    return true;
    J2C_TODO("try/catch não traduzido", "Throwable");
}
