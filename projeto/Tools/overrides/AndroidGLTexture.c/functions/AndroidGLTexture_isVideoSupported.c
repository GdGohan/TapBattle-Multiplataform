/* Textura de video: precisa do FFmpeg (src/video_tex.c). Funciona em ES 1.1 e ES 2.0. */
bool AndroidGLTexture_isVideoSupported(void) {
    return tcb_vtex_supported();
}
