/* completo: escreve a representação textual GDT em UTF-8 via OutputStream C. */
void GdtExtractor_process(const char * pacName, const char * index, int8_t * src, int32_t dataPos, int32_t dataSize, File * outDir) {
    int8_t * data = J2C_NEWARR(int8_t, dataSize);
    J2C_arraycopy(src, dataPos, data, 0, dataSize, sizeof(*(data)));
    const char * dump = GdtExtractor_extractGdtStream(data);
    if ((!File_exists(outDir))) {
        File_mkdirs(outDir);
    }
    File * out = File_new2(outDir, J2C_concat(index, ".gdt.txt"));
    FileOutputStream * os = FileOutputStream_new(out);
    OutputStream_writeArray(((OutputStream *)(os)), Str_getBytes(dump));
    OutputStream_close(((OutputStream *)(os)));
}
