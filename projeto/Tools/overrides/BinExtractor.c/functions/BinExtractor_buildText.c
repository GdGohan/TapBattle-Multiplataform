/* parcial: 0 TODO */
const char * BinExtractor_buildText(int8_t * data, int32_t count, int32_t * offsets, int32_t * cols, int32_t * rows, int32_t pastaFixa, const char * name, bool rawOnly) {
    /* O texto sai num arquivo temporário (tmpfile) e volta como string; é o
     * equivalente C do StringWriter do Java, que o runtime ainda não tem. */
    OutputStream mem;
    mem.fp = tmpfile();
    mem.fd = -1;
    if ((mem.fp == NULL)) {
        return "";
    }
    BufferedWriter * w = BufferedWriter_new(&mem);
    BufferedWriter_write(w, J2C_concat(J2C_concat("BIN_CNV_ {$COUNT: ", Str_valueOfI((int32_t)(count))), ",\n"));
    for (int32_t i = 0; (i < count); (i++)) {
        {
        int32_t start = J2C_maxI(0, J2C_minI(offsets[i], J2C_ALEN(data)));
        int32_t end = J2C_maxI(start, J2C_minI(offsets[(i + 1)], J2C_ALEN(data)));
        int32_t size = (end - start);
        BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("   $HDAT_", Str_valueOfI((int32_t)(i))), ":{$info:{$COL: "), Str_valueOfI((int32_t)(cols[i]))), ", $ROW: "), Str_valueOfI((int32_t)(rows[i]))), ", $SZ: &"), Str_format("%08X", (int64_t)(size))), "},\n"));
        if ((size > 0)) {
            {
            int8_t * block = J2C_NEWARR(int8_t, size);
            J2C_arraycopy(data, start, block, 0, size, sizeof(*(block)));
            if (rawOnly) {
                BinExtractor_writeRaw(w, block, cols[i]);
            } else if (BinExtractor_isSkipped(name, i)) {
                {
                BufferedWriter_write(w, "      // Desligado em BinExtractor.SKIP_HDATS — bytes originais, sem o extractor detalhado.\n");
                BinExtractor_writeRaw(w, block, cols[i]);
                }
            } else {
                {
                BinExtractor_writeVerifiedBlock(w, block, pastaFixa, i, cols[i], rows[i], size);
                }
            }
            }
        } else {
            {
            BufferedWriter_write(w, "      $RAW:null\n");
            }
        }
        BufferedWriter_write(w, "   },\n");
        }
    }
    BufferedWriter_write(w, "}");
    BufferedWriter_flush(w);
    J2CSB * sb = J2CSB_new();
    long size = ftell(mem.fp);
    if ((size > 0)) {
        char * buf = (char *)(malloc((size_t)(size + 1)));
        if ((buf != NULL)) {
            rewind(mem.fp);
            size_t got = fread(buf, 1, (size_t)(size), mem.fp);
            buf[got] = 0;
            J2CSB_append(sb, buf);
            free(buf);
        }
    }
    fclose(mem.fp);
    return J2CSB_str(sb);
}
