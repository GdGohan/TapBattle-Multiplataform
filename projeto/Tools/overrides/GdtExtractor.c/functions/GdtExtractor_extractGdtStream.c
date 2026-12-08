/* completo: monta texto GDT sem os TODOs de int.append gerados pelo J2C. */
const char * GdtExtractor_extractGdtStream(int8_t * data) {
    J2CSB * out = J2CSB_new();
    if ((J2C_ALEN(data) < 8)) {
        return "INVALID_GDT\n";
    }
    const char * magic = Str_fromBytesRange(data, 0, 7);
    if ((!Str_eq(magic, "gdt1.00"))) {
        return "INVALID_GDT\n";
    }
    J2CSB_append(out, "GDT_STREAM_ {\n");
    int32_t pos = 8;
    int32_t rec = 0;
    while ((pos < J2C_ALEN(data))) {
        {
        J2CSB_append(J2CSB_appendI(J2CSB_append(out, "   $BLK_"), (rec++)), ": ");
        int32_t strLen = GdtExtractor_detectSJISString(data, pos);
        if ((strLen > 0)) {
            {
            const char * s = Str_fromBytesRange(data, pos, strLen);
            (s = GdtExtractor_escape(s));
            J2CSB_append(J2CSB_append(J2CSB_append(out, "{ $STR:\""), s), "\" },\n");
            (pos += strLen);
            continue;
            }
        }
        int32_t dump = J2C_minI(16, (J2C_ALEN(data) - pos));
        J2CSB_append(out, "{ $RAW:B[");
        for (int32_t i = 0; (i < dump); (i++)) {
            {
            J2CSB_append(J2CSB_append(J2CSB_append(out, "&"), Str_format("%02X", (int64_t)((data[(pos + i)] & 0xFF)))), ",");
            }
        }
        J2CSB_append(out, "] },\n");
        (pos += dump);
        }
    }
    J2CSB_append(out, "}\n");
    return J2CSB_str(out);
}
