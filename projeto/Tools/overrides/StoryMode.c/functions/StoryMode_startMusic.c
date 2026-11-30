void StoryMode_startMusic(const char * audio, float f, MediaPlayer * mp, const char * loop) {
    if ((((mp == NULL) || (audio == NULL)) || Str_isEmpty(audio))) {
        return;
    }
    /* J2C_REVIEW: try/catch aproximado */
    const char * filePath = File_getAbsolutePath(Utility_getFile(J2C_concat("Config/", audio)));
    if (MediaPlayer_isPlaying(mp)) {
        MediaPlayer_stop(mp);
    }
    MediaPlayer_reset(mp);
    if ((mp == NULL)) {
        (mp = MediaPlayer_new());
    }
    MediaPlayer_setDataSource(mp, filePath);
    MediaPlayer_prepare(mp);
    MediaPlayer_setVolume(mp, f, f);
    MediaPlayer_setLooping(mp, ((loop != NULL) && Str_eq(loop, "true")));
    MediaPlayer_start(mp);
    J2C_TODO("try/catch não traduzido", "Throwable");
}
