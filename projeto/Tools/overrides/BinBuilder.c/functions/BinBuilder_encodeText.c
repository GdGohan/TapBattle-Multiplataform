int8_t * BinBuilder_encodeText(const char * s, Charset * cs) {
    ByteArrayOutputStream * out = ByteArrayOutputStream_new();
    J2CSB * pending = J2CSB_new();
    for (int32_t i = 0; (i < Str_len(s)); (i++)) {
        {
        uint16_t c = Str_charAt(s, i);
        if (((c == '\\') && ((i + 1) < Str_len(s)))) {
            {
            uint16_t n = Str_charAt(s, (i + 1));
            if (((((n == 'x') && ((i + 3) < Str_len(s))) && BinBuilder_isHex(Str_charAt(s, (i + 2)))) && BinBuilder_isHex(Str_charAt(s, (i + 3))))) {
                {
                int8_t * e = Str_getBytes(J2CSB_str(pending));
                ByteArrayOutputStream_write(out, e, 0, J2C_ALEN(e));
                J2CSB_setLen(pending, 0);
                ByteArrayOutputStream_writeByte(out, ((int32_t)(J2C_parseIntRadix((const char *)(Str_sub2(s, (i + 2), (i + 4))), (int32_t)(16)))));
                (i += 3);
                continue;
                }
            }
            if ((n == 'n')) {
                {
                J2CSB_appendC(pending, '\n');
                (i++);
                continue;
                }
            }
            if ((n == 'r')) {
                {
                J2CSB_appendC(pending, '\r');
                (i++);
                continue;
                }
            }
            if (((n == '"') || (n == '\\'))) {
                {
                J2CSB_appendC(pending, n);
                (i++);
                continue;
                }
            }
            }
        }
        J2CSB_appendC(pending, c);
        }
    }
    int8_t * e = Str_getBytes(J2CSB_str(pending));
    ByteArrayOutputStream_write(out, e, 0, J2C_ALEN(e));
    return ByteArrayOutputStream_toByteArray(out);
}
