int32_t PacBuilder_descobrirAnoCount(int8_t * bytes) {
    if (bytes == NULL) return 0;
    const char * text = Str_fromBytes(bytes);
    if (text == NULL) return 0;
    const char * p = text;
    int32_t max = -1;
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
    return max < 0 ? 0 : max + 1;
}
