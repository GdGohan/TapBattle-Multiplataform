void AndroidGLTexture_releaseVideo(AndroidGLTexture *self, bool glValid) {
    (void)glValid;
    if (self->video != NULL) { tcb_vtex_close((TcbVTex *)self->video); self->video = NULL; }
    self->isVideo = false;
}
