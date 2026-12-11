const char *BinExtractor_quoteText(int8_t *chunk) {
    /* Java: UTF-8 valido -> "texto" (legivel); SJIS"..." (Shift_JIS) e o resto -> \xHH por byte. O runtime C nao tem charsets, entao
       SJIS cai em \xHH (valido na sintaxe do Dump e volta exatamente aos mesmos bytes); UTF-8 e validado aqui, de forma estrita. */
    const uint8_t *p = (const uint8_t *)chunk; int32_t n = (int32_t)J2C_ALEN(chunk), i = 0; bool utf8 = true;
    while (i < n && utf8) {
        uint8_t b = p[i]; int32_t len = b < 0x80 ? 1 : (b >= 0xC2 && b <= 0xDF) ? 2 : (b >= 0xE0 && b <= 0xEF) ? 3 : (b >= 0xF0 && b <= 0xF4) ? 4 : 0;
        if (!len || i + len > n) { utf8 = false; break; }
        for (int32_t k = 1; k < len; k++) if ((p[i + k] & 0xC0) != 0x80) utf8 = false;
        if (utf8 && len == 3 && ((b == 0xE0 && p[i + 1] < 0xA0) || (b == 0xED && p[i + 1] > 0x9F))) utf8 = false;
        if (utf8 && len == 4 && ((b == 0xF0 && p[i + 1] < 0x90) || (b == 0xF4 && p[i + 1] > 0x8F))) utf8 = false;
        i += len;
    }
    J2CSB *sb = J2CSB_new();
    J2CSB_appendC(sb, '"');
    for (i = 0; i < n; i++) {
        uint8_t b = p[i];
        if (!utf8) { J2CSB_append(sb, "\\x"); J2CSB_append(sb, BinExtractor_HEX_TABLE[b]); }
        else if (b == '\\') J2CSB_append(sb, "\\\\");
        else if (b == '"') J2CSB_append(sb, "\\\"");
        else if (b == '\n') J2CSB_append(sb, "\\n");
        else if (b == '\r') J2CSB_append(sb, "\\r");
        else if (b < 0x20 || b == 0x7F) { J2CSB_append(sb, "\\x"); J2CSB_append(sb, BinExtractor_HEX_TABLE[b]); }
        else { char one[2] = { (char)b, 0 }; J2CSB_append(sb, one); }
    }
    J2CSB_appendC(sb, '"');
    return J2CSB_str(sb);
}
