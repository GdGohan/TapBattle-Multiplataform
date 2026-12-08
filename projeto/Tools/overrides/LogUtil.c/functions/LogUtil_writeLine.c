static void LogUtil_writeLine(File *f, const char *msg) {
    if (f != NULL && File_getParentFile(f) != NULL) File_mkdirs(File_getParentFile(f));
    FileOutputStream *w = FileOutputStream_newAppend(f, true);
    if (w != NULL) {
        const char *line = msg == NULL ? "<null>" : msg;
        OutputStream_write(((OutputStream *)(w)), (const uint8_t *)line, 0, (int32_t)strlen(line));
        OutputStream_write(((OutputStream *)(w)), (const uint8_t *)"\n", 0, 1);
        OutputStream_close(((OutputStream *)(w)));
    }
}
