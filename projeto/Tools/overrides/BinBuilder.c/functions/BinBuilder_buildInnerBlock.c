int8_t * BinBuilder_buildInnerBlock(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter) {
    int8_t * result;
    if (((result = hdatChar_processBuild(block, xsize, ysize, reporter)) != NULL)) {
        return result;
    }
    if (((result = hdatGD_processBuild(block, xsize, ysize, reporter)) != NULL)) {
        return result;
    }
    if (((result = hdatBack_processBuild(block, xsize, ysize, reporter)) != NULL)) {
        return result;
    }
    ByteArrayOutputStream * baos = ByteArrayOutputStream_new();
    if (Str_contains(block, "$TXT:")) {
        {
        Matcher * m = Pattern_matcher(Pattern_compile(J2C_concat("\\$T_\\d+:\\s*(SJIS)?", BinBuilder_QUOTED_TEXT)), block);
        int32_t linhas = 0;
        Charset * sjis = NULL;
        while (Matcher_find(m)) {
            {
            Charset * cs = NULL; /* BinBuilder_encodeText usa UTF-8 para bytes sem prefixo SJIS. */
            if ((Matcher_group(m, 1) != NULL)) {
                {
                if ((sjis == NULL)) {
                    (sjis = BinExtractor_shiftJis());
                }
                if ((sjis == NULL)) {
                    if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)("Shift_JIS não existe nesta plataforma ($T_ com SJIS\"\")"))))) return (int8_t *)0;   /* ninguem captura: sai como o Java (sem o crash) */
                }
                (cs = sjis);
                }
            }
            int8_t * b = BinBuilder_encodeText(Matcher_group(m, 2), cs);
            BinBuilder_writeShortBE(baos, J2C_ALEN(b));
            ByteArrayOutputStream_writeArray(baos, b);
            (linhas++);
            }
        }
        for (; (linhas < ysize); (linhas++)) {
            BinBuilder_writeShortBE(baos, 0);
        }
        return ByteArrayOutputStream_toByteArray(baos);
        }
    }
    if (Str_contains(block, "$DEF_BACKGROUND")) {
        {
        Matcher * m = Pattern_matcher(Pattern_compile("\\$DEF_BACKGROUND:(\\d+)"), block);
        if (Matcher_find(m)) {
            ByteArrayOutputStream_writeByte(baos, (((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10)))) & 0xFF));
        }
        return ByteArrayOutputStream_toByteArray(baos);
        }
    }
    if ((Str_contains(block, "$RAW:B[") && Str_contains(block, "&"))) {
        {
        int32_t start = Str_indexOf(block, "[");
        int32_t end = Str_lastIndexOf(block, "]");
        if (((start != (-1)) && (end > start))) {
            {
            Matcher * m = Pattern_matcher(Pattern_compile("&([0-9A-Fa-f]{2})"), Str_sub2(block, start, end));
            while (Matcher_find(m)) {
                ByteArrayOutputStream_writeByte(baos, ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(16)))));
            }
            }
        }
        return ByteArrayOutputStream_toByteArray(baos);
        }
    }
    return J2C_NEWARR(int8_t, 0);
}
