const char *BinExtractor_quoteText(int8_t *chunk) {
    /* Emit every source byte as \xHH. This is valid Dump syntax and, unlike
       the generated Charset path, works on every target and round-trips exactly. */
    J2CSB *sb = J2CSB_new();
    J2CSB_appendC(sb, '"');
    for (int32_t i = 0; i < J2C_ALEN(chunk); i++) {
        uint8_t b = (uint8_t)chunk[i];
        J2CSB_append(sb, "\\x");
        J2CSB_append(sb, BinExtractor_HEX_TABLE[b]);
    }
    J2CSB_appendC(sb, '"');
    return J2CSB_str(sb);
}
