bool Utility_writeDataFile__0(Context * context, const char * str, int8_t * bArr, bool z) {
    Log_e("write ls", str);
    /* Nao abrir (e truncar) o arquivo se nao ha dados: antes o FileOutputStream_new zerava o destino. */
    if (bArr == NULL) return false;
    File * dir = (z ? File_new(Context_getFilesDir(context)) : AndroidData_getFile(context, ""));
    File * f = File_new2(dir, str);
    File * parent = File_getParentFile(f);
    if (!File_exists(parent)) File_mkdirs(parent);
    FileOutputStream * fos = FileOutputStream_new(f);
    bool ok = (fos != NULL && fos->out.fp != NULL);
    if (ok) {
        OutputStream_write(&fos->out, (const uint8_t *)bArr, 0, (int32_t)J2C_ALEN(bArr));
        OutputStream_flush(&fos->out);
        FileOutputStream_close(fos);
    } else {
        Log_ef("Utility", "writeDataFile: nao abriu %s", f->path);
    }
    free(fos); free(parent); free(f); free(dir);
    return ok;
}
