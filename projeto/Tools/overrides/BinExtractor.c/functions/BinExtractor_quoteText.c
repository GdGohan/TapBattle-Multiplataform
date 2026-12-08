const char * BinExtractor_quoteText(int8_t * chunk) {
    const char * s = BinExtractor_decodeExact(chunk, J2C_TODO("campo de objeto sem tipo", "UTF_8"));
    if ((s != NULL)) {
        return J2C_concat(J2C_concat("\"", BinExtractor_escapeText(s)), "\"");
    }
    Charset * sjis = BinExtractor_shiftJis();
    if (((sjis != NULL) && ((s = BinExtractor_decodeExact(chunk, sjis)) != NULL))) {
        return J2C_concat(J2C_concat("SJIS\"", BinExtractor_escapeText(s)), "\"");
    }
    J2CSB * sb = J2CSB_append(J2CSB_new(), "\"");
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(chunk); j2c_iNone++) {
        int8_t b = chunk[j2c_iNone];
        J2CSB_append(J2CSB_append(sb, "\\x"), BinExtractor_HEX_TABLE[(b & 0xFF)]);
    }
    return J2CSB_str(J2CSB_appendC(sb, '"'));
}
