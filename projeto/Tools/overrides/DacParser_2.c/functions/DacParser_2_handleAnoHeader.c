void DacParser_2_handleAnoHeader(DacParser_2 * self, const char * t) {
    if (self == NULL || self->rebuilder == NULL || t == NULL) return;
    const char * p = strstr(t, "$ANO_");
    if (p == NULL) return;
    p += 5;
    while ((*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n' || *p == '\f' || *p == '\v')) p++;
    if (*p < '0' || *p > '9') return;
    int64_t value = 0;
    while (*p >= '0' && *p <= '9') {
        int32_t digit = *p - '0';
        if (value > (32766 - digit) / 10) return;
        value = value * 10 + digit;
        p++;
    }
    if (value >= DacRebuilder_getAnoCount(self->rebuilder)) return;
    self->currentAno = DacRebuilder_getAno(self->rebuilder, (int32_t)value);
    self->currentAno->used = true;
}
