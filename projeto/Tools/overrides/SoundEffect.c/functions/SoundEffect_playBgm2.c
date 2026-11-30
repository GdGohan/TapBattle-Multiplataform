void SoundEffect_playBgm2(SoundEffect *self, Context * context, const char * str, float f, bool z) {
    Log_e("Era 5", str);
    if ((f == 0)) {
        return;
    }
    if ((self->mp != NULL)) {
        {
        if (MediaPlayer_isPlaying(self->mp)) {
            {
            MediaPlayer_stop(self->mp);
            }
        }
        MediaPlayer_reset(self->mp);
        }
    }
    if ((self->mp == NULL)) {
        {
        (self->mp = MediaPlayer_new());
        }
    }
    /* J2C_REVIEW: try/catch aproximado */
    if (AndroidData_assets) {
        {
        AssetFileDescriptor * openFd = NULL;
        /* J2C_REVIEW: try/catch aproximado */
        (openFd = AssetManager_openFd(Context_getAssets(context), J2C_concat(str, ".ogg"), NULL));
        J2C_TODO("try/catch não traduzido", "Throwable");
        if ((openFd != NULL)) {
            MediaPlayer_setDataSourceAsset(self->mp, openFd);
            AssetFileDescriptor_close(openFd);
            free(openFd);
        }
        }
    } else {
        {
        const char * filePath = File_getAbsolutePath(AndroidData_getFile(context, J2C_concat(str, ".ogg")));
        MediaPlayer_setDataSource(self->mp, filePath);
        }
    }
    MediaPlayer_prepare(self->mp);
    J2C_TODO("try/catch não traduzido", "Throwable");
    MediaPlayer_setVolume(self->mp, f, f);
    MediaPlayer_setLooping(self->mp, z);
    MediaPlayer_start(self->mp);
    MediaPlayer_setOnCompletionListener(self->mp, NULL, NULL);   /* onCompletion() e vazio no Java; self nao e funcao */
}
