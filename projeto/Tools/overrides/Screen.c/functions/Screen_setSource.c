bool Screen_setSource(Screen *self, MediaPlayer * p, const char * name) {
    if (AndroidData_assets) {
        {
        /* J2C_REVIEW: try/catch aproximado */
        AssetFileDescriptor * afd = AssetManager_openFd(Context_getAssets(self->ctx), J2C_concat(name, ".ogg"), NULL);
        /* J2C_REVIEW: try/catch aproximado */
        MediaPlayer_setDataSourceAsset(p, afd);
        J2C_TODO("finally só no fluxo normal");
        AssetFileDescriptor_close(afd);
        return true;
        J2C_TODO("try/catch não traduzido", "Throwable");
        }
    }
    File * f = AndroidData_getFile(self->ctx, J2C_concat(name, ".ogg"));
    if ((!File_isFile(f))) {
        return false;
    }
    MediaPlayer_setDataSource(p, File_getAbsolutePath(f));
    return true;
}
