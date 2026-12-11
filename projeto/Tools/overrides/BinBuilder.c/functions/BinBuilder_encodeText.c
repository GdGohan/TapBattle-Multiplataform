int8_t * BinBuilder_encodeText(const char * s, Charset * cs) {
    /* Trabalha em BYTES: no runtime C a string ja e UTF-8, Str_charAt devolve um byte e J2CSB_appendC recodificaria cada byte >= 0x80
       (texto nao-ASCII saia corrompido). cs != NULL = SJIS: o trecho de texto (UTF-8) vira Shift_JIS; \xHH entra cru; sem cs fica UTF-8. */
    ByteArrayOutputStream * out = ByteArrayOutputStream_new();
    int32_t n = Str_len(s), pl = 0;
    char * pend = (char *)malloc((size_t)n + 1);
    for (int32_t i = 0; (i < n); (i++)) {
        uint8_t c = (uint8_t)s[i];
        if (((c == '\\') && ((i + 1) < n))) {
            uint8_t nx = (uint8_t)s[i + 1];
            if ((nx == 'x') && ((i + 3) < n) && BinBuilder_isHex((uint16_t)(uint8_t)s[i + 2]) && BinBuilder_isHex((uint16_t)(uint8_t)s[i + 3])) {
                if (pl > 0) {
                    pend[pl] = 0;
                    if (cs != NULL) { int8_t * e = J2C_sjisFromUtf8(pend); ByteArrayOutputStream_write(out, e, 0, J2C_ALEN(e)); }
                    else { ByteArrayOutputStream_write(out, (const int8_t *)pend, 0, pl); }
                    pl = 0;
                }
                int32_t v = 0;
                for (int32_t k = 2; k <= 3; k++) { uint8_t h = (uint8_t)s[i + k]; v = (v << 4) | (h <= '9' ? h - '0' : (h | 0x20) - 'a' + 10); }
                ByteArrayOutputStream_writeByte(out, v);
                i += 3;
                continue;
            }
            if (nx == 'n') { pend[pl++] = '\n'; i++; continue; }
            if (nx == 'r') { pend[pl++] = '\r'; i++; continue; }
            if (nx == '"' || nx == '\\') { pend[pl++] = (char)nx; i++; continue; }
        }
        pend[pl++] = (char)c;
    }
    if (pl > 0) {
        pend[pl] = 0;
        if (cs != NULL) { int8_t * e = J2C_sjisFromUtf8(pend); ByteArrayOutputStream_write(out, e, 0, J2C_ALEN(e)); }
        else { ByteArrayOutputStream_write(out, (const int8_t *)pend, 0, pl); }
    }
    free(pend);
    return ByteArrayOutputStream_toByteArray(out);
}
