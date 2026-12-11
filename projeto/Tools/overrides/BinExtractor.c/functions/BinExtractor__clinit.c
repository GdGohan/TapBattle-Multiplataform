void BinExtractor__clinit(void) {
    BinExtractor_SKIP_HDATS = J2C_ARRLIT(const char *, 0, 0);
    BinExtractor_HEX_TABLE = J2C_NEWARR(const char *, 256);
    /* static { for (i < 256) HEX_TABLE[i] = String.format("%02X", i); } -- o j2c perdia o laco e o $RAW saia como "&null" */
    for (int32_t i = 0; (i < 256); (i++)) {
        static char hex[256][3];                       /* permanente: Str_format usa o arena do frame, que e liberado */
        hex[i][0] = "0123456789ABCDEF"[(i >> 4) & 15]; hex[i][1] = "0123456789ABCDEF"[i & 15]; hex[i][2] = 0;
        BinExtractor_HEX_TABLE[i] = hex[i];
    }
}
