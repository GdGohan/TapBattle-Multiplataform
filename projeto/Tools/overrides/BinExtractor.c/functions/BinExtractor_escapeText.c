const char * BinExtractor_escapeText(const char * s) {
    J2CSB * sb = J2CSB_new();
    for (int32_t i = 0; (i < Str_len(s)); (i++)) {
        {
        uint16_t c = Str_charAt(s, i);
        if ((c == '\\')) {
            J2CSB_append(sb, "\\\\");
        } else if ((c == '"')) {
            J2CSB_append(sb, "\\\"");
        } else if ((c == '\n')) {
            J2CSB_append(sb, "\\n");
        } else if ((c == '\r')) {
            J2CSB_append(sb, "\\r");
        } else if (((c < 0x20) || (c == 0x7F))) {
            J2CSB_append(J2CSB_append(sb, "\\x"), BinExtractor_HEX_TABLE[c]);
        } else {
            J2CSB_appendC(sb, c);
        }
        }
    }
    return J2CSB_str(sb);
}
