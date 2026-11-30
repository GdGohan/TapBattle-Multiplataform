bool Utility_writeDataFile__2(const char * str, int8_t * bArr, int32_t i, int32_t i2, int32_t i3, bool z) {
    (void)z;
    if (bArr == NULL) return false;
    if ((i + i2) > J2C_ALEN(bArr)) i2 = (J2C_ALEN(bArr) - i);
    if (i2 <= 0) return false;
    char path[512];
    snprintf(path, sizeof path, "%s/%s", Context_getFilesDir(Utility_activ), str);
    File * f = File_new(path);
    File * parent = File_getParentFile(f);
    if (!File_exists(parent)) File_mkdirs(parent);
    /* "rw" do Java: abre sem truncar (cria se nao existir), vai ao offset i3 e grava so o trecho. */
    RandomAccessFile * raf = RandomAccessFile_new(f, "rw");
    bool ok = (raf != NULL && raf->fp != NULL);
    if (ok) {
        RandomAccessFile_seek(raf, i3);
        RandomAccessFile_write(raf, (const uint8_t *)bArr, i, i2);
        RandomAccessFile_close(raf);
    }
    free(raf); free(parent); free(f);
    return ok;
}
