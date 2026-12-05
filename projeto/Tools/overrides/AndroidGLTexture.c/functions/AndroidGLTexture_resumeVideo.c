void AndroidGLTexture_resumeVideo(AndroidGLTexture *self) {
    if (self->video != NULL) tcb_vtex_pause((TcbVTex *)self->video, false);
}
