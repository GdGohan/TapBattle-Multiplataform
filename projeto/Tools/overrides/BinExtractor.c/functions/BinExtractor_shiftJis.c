Charset * BinExtractor_shiftJis(void) {
    /* O runtime C nao tem java.nio.charset: Shift_JIS (CP932) e feito por J2C_sjisFromUtf8/J2C_sjisDecodeStrict (j2c_sjis.c).
       O ponteiro so serve de marcador "SJIS" para encodeText/decodeExact. */
    static int sjis_tag;
    return (Charset *)&sjis_tag;
}
