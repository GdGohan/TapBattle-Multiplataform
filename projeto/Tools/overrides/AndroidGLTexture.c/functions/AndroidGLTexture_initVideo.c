bool AndroidGLTexture_initVideo(AndroidGLTexture *self, GL10 * gl, int8_t * bArr, int32_t offset, int32_t length, int32_t kind, bool smooth) {
    if (!AndroidGLTexture_isVideoSupported()) {
        Log_w(AndroidGLTexture_TAG, J2C_concat(J2C_concat("video (", FormatDetector_name(kind)), "): build sem FFmpeg, ignorado"));
        return false;
    }
    TcbVTex * v = tcb_vtex_open(bArr + offset, length);
    if (!v) return false;
    int w = 0, h = 0;
    const uint32_t * px = tcb_vtex_frame(v, true, &w, &h);
    Bitmap * b = px ? Bitmap_createBitmap(w, h, Bitmap_Config_ARGB_8888) : NULL;
    if (!b) { tcb_vtex_close(v); return false; }
    memcpy(b->pixels, px, (size_t)w * h * 4);
    if (self->tex == NULL) self->tex = J2C_NEWARR(int32_t, 1);
    self->isSmooth = smooth;
    self->textureCreated = AndroidGLTexture_loadTexture__1(self, gl, b, smooth);
    Bitmap_destroy(b);
    if (!self->textureCreated) { tcb_vtex_close(v); return false; }
    self->video = (VideoTexture *)v;                           /* no port, o campo guarda o decodificador proprio */
    self->isVideo = true;
    if (Utility_GIFtex != NULL) J2CList_add(Utility_GIFtex, (void *)(self));
    return true;
}
