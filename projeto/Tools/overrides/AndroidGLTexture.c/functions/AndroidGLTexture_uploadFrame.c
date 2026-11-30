bool AndroidGLTexture_uploadFrame(AndroidGLTexture *self, GL10 * gl, Bitmap * frame, bool smooth) {
    if ((frame == NULL)) {
        return false;
    }
    if ((self->tex == NULL)) {
        (self->tex = J2C_NEWARR(int32_t, 1));
    }
    if ((self->tex[0] != 0)) {
        {
        /* J2C_REVIEW: try/catch aproximado */
        GL10 * g = AndroidGLTexture_glFor(gl);
        if ((g == NULL)) {
            return false;
        }
        glBindTexture(GL_TEXTURE_2D, (GLuint)self->tex[0]);
        GLUtils_texImage2D(3553, 0, frame, 0);
        (self->width = Bitmap_getWidth(frame));
        (self->height = Bitmap_getHeight(frame));
        return true;
        J2C_TODO("try/catch não traduzido", "Throwable");
        }
    }
    return AndroidGLTexture_loadTexture__1(self, gl, frame, smooth);
}
