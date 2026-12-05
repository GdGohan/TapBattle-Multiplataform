void AndroidGLTexture_updateVideoFrame(AndroidGLTexture *self, GL10 * gl) {
    if (gl == NULL) return;
    if (self->video == NULL) { self->isVideo = false; return; }
    bool used = self->usedThisFrame;
    self->usedThisFrame = false;
    int w = 0, h = 0;
    const uint32_t * px = tcb_vtex_frame((TcbVTex *)self->video, used, &w, &h);
    if (!px) return;                                           /* quadro igual ao anterior, ou textura fora da tela */
    Bitmap * b = Bitmap_createBitmap(w, h, Bitmap_Config_ARGB_8888);
    if (!b) return;
    memcpy(b->pixels, px, (size_t)w * h * 4);
    AndroidGLTexture_uploadFrame(self, gl, b, self->isSmooth);
    Bitmap_destroy(b);
}
