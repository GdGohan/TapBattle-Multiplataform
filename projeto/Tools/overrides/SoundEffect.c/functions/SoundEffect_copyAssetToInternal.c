const char * SoundEffect_copyAssetToInternal(SoundEffect *self, Context * context, const char * filename) {
    /* J2C_REVIEW: try/catch aproximado */
    File * outFile = File_new2(Context_getCacheDir(context), filename);
    InputStream * in = AssetManager_openIS(Context_getAssets(context), filename);
    FileOutputStream * out = FileOutputStream_new(outFile);
    int8_t * buffer = J2C_NEWARR(int8_t, 1024);
    int32_t read;
    while (((read = InputStream_readArray(in, buffer)) != (-1))) {
        {
        OutputStream_write(&out->out, (const uint8_t *)buffer, 0, read);
        }
    }
    InputStream_close(in);
    OutputStream_flush(&out->out);
    FileOutputStream_close(out);
    return File_getAbsolutePath(outFile);
    J2C_TODO("try/catch não traduzido", "Throwable");
}
