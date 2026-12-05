void AndroidGLTexture_pauseVideo(AndroidGLTexture *self) {
    if (self->video != NULL) tcb_vtex_pause((TcbVTex *)self->video, true);
}
