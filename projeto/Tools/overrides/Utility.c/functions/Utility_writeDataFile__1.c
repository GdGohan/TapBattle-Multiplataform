bool Utility_writeDataFile__1(Context * context, File * file, int8_t * data) {
    (void)context;
    if (file == NULL || data == NULL) return false;      /* nao truncar sem dados */
    File * parent = File_getParentFile(file);
    if (!File_exists(parent)) File_mkdirs(parent);
    free(parent);
    FileOutputStream * fos = FileOutputStream_new(file);
    if (fos == NULL || fos->out.fp == NULL) { free(fos); return false; }
    OutputStream_write(&fos->out, (const uint8_t *)data, 0, (int32_t)J2C_ALEN(data));
    OutputStream_flush(&fos->out);
    FileOutputStream_close(fos);
    free(fos);
    return true;
}
