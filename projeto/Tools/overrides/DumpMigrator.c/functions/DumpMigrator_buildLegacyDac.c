int8_t * DumpMigrator_buildLegacyDac(const char * text) {
    int32_t max = -1;
    if (text != NULL) {
        const char * p = text;
        while ((p = strstr(p, "$ANO_")) != NULL) {
            p += 5;
            while ((*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n' || *p == '\f' || *p == '\v')) p++;
            if (*p < '0' || *p > '9') continue;
            int64_t value = 0;
            bool tooLarge = false;
            while (*p >= '0' && *p <= '9') {
                int32_t digit = *p - '0';
                if (value > (32766 - digit) / 10) tooLarge = true;
                if (!tooLarge) value = value * 10 + digit;
                p++;
            }
            if (!tooLarge && value > max) max = (int32_t)value;
        }
    }
    int32_t anoCount = max < 0 ? 0 : max + 1;
    if (anoCount <= 0) {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_Exception, "DAC sem $ANO_")))) return NULL;
    }
    int8_t * bytes = Str_getBytes(text);
    return DacRebuilder_build(DacParser_2_parse(DacParser_2_new(ByteArrayInputStream_new(bytes), anoCount)));
}
