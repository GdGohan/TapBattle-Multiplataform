/* Integer.parseInt(v.trim().replaceAll("\\s+", "")) com catch -> def. Antes strtol recebia NULL (travava ao abrir a selecao de personagem). */
int32_t ExtraModes_toInt(const char * v, int32_t def) {
    if (v == NULL) {
        return def;
    }
    char buf[32];
    size_t n = 0;
    for (const char *p = v; *p; p++) {
        if (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n' || *p == '\f' || *p == '\v') {
            continue;
        }
        if (n + 1 >= sizeof buf) {
            return def;
        }
        buf[n++] = *p;
    }
    buf[n] = 0;
    size_t i = (n > 0 && (buf[0] == '-' || buf[0] == '+')) ? 1 : 0;
    if (i >= n) {
        return def;
    }
    for (size_t k = i; k < n; k++) {
        if (buf[k] < '0' || buf[k] > '9') {
            return def;
        }
    }
    errno = 0;
    long r = strtol(buf, NULL, 10);
    if (errno == ERANGE || r < INT32_MIN || r > INT32_MAX) {
        return def;
    }
    return (int32_t)r;
}
