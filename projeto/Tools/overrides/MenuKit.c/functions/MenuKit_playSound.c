void MenuKit_playSound(Context * ctx, const char * fileName) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    File * f = AndroidData_getFile(ctx, fileName);
    if ((!File_exists(f))) {
        return;
    }
    MediaPlayer * p = MediaPlayer_new();
    MediaPlayer_setDataSource(p, File_getAbsolutePath(f));
    MediaPlayer_setOnPreparedListener(p, (MediaPlayer_Listener)j2c_tramp_MediaPlayer_Listener_onPrepared_1, (void *)(MenuKit_anon1_new()));
    MediaPlayer_setOnCompletionListener(p, (MediaPlayer_Listener)j2c_tramp_MediaPlayer_Listener_onCompletion_1, (void *)(MenuKit_anon2_new()));
    MediaPlayer_setOnErrorListener(p, (MediaPlayer_ErrorListener)j2c_tramp_MediaPlayer_ErrorListener_onError_3, (void *)(MenuKit_anon3_new()));
    MediaPlayer_prepareAsync(p);
}
