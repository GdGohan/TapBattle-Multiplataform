void BinExtractor_writeVerifiedBlock(BufferedWriter *w, int8_t *data, int32_t pasta, int32_t hdat, int32_t xsize, int32_t ysize, int32_t size) {
    OutputStream mem;
    mem.fp = tmpfile();
    mem.fd = -1;
    if (mem.fp == NULL) {
        BinExtractor_writeRaw(w, data, xsize);
        return;
    }

    BufferedWriter *tmp = BufferedWriter_new(&mem);
    bool wrote = BinExtractor_writeFormatted(tmp, data, pasta, hdat, xsize, ysize);
    BufferedWriter_flush(tmp);
    long n = ftell(mem.fp);
    char *formatted = NULL;
    if (wrote && n >= 0) {
        formatted = (char *)malloc((size_t)n + 1);
        if (formatted != NULL) {
            rewind(mem.fp);
            size_t got = fread(formatted, 1, (size_t)n, mem.fp);
            formatted[got] = '\0';
            if ((long)got != n) {
                free(formatted);
                formatted = NULL;
            }
        }
    }
    fclose(mem.fp);

    if (formatted != NULL) {
        const char *asBlock = J2C_concat(
            J2C_concat(
                J2C_concat(
                    J2C_concat(
                        J2C_concat(
                            J2C_concat(
                                J2C_concat(
                                    J2C_concat(
                                        J2C_concat(
                                            J2C_concat("   $HDAT_", Str_valueOfI(hdat)),
                                            ":{$info:{$COL: "),
                                        Str_valueOfI(xsize)),
                                    ", $ROW: "),
                                Str_valueOfI(ysize)),
                            ", $SZ: &"),
                        Str_format("%08X", (int64_t)size)),
                    "},\n"),
                formatted),
            "   },\n");
        int8_t *rebuilt = NULL;
        {
            J2CExFrame frame;
            static const int32_t catches[] = { J2C_EX_Exception };
            J2C_ex_push(&frame, catches, 1);
            if (setjmp(frame.jb) == 0) {
                rebuilt = BinBuilder_buildHdatBlock(asBlock, xsize, ysize);
                J2C_ex_pop(&frame);
            } else {
                rebuilt = NULL;
            }
        }
        if (rebuilt != NULL && J2C_ALEN(rebuilt) == J2C_ALEN(data) &&
            memcmp(rebuilt, data, (size_t)J2C_ALEN(data)) == 0) {
            BufferedWriter_write(w, formatted);
            free(formatted);
            return;
        }
        BufferedWriter_write(w, "      // Formato detalhado deste HDAT não reproduz os bytes originais\n");
        BufferedWriter_write(w, "      // (tamanho/colunas diferentes do esperado) — gravado em $RAW para não perder dado.\n");
        free(formatted);
    }
    BinExtractor_writeRaw(w, data, xsize);
}
