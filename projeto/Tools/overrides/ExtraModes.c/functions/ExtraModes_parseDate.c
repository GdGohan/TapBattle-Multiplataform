/* AAAA-MM-DD -> millis locais (Calendar do Java). Antes devolvia sempre 0: todo evento com end= aparecia como expirado. */
int64_t ExtraModes_parseDate(const char * v, bool endOfDay) {
    int y = 0, m = 0, d = 0;
    if (v == NULL || v[strspn(v, " ")] == 0) {
        return (endOfDay ? Long_MAX_VALUE : 0);
    }
    if (sscanf(v, " %d - %d - %d", &y, &m, &d) != 3 || m < 1 || m > 12 || d < 1 || d > 31) {
        return (endOfDay ? 0 : Long_MAX_VALUE);   /* data invalida: evento indisponivel */
    }
    struct tm t;
    memset(&t, 0, sizeof t);
    t.tm_year = y - 1900;
    t.tm_mon = m - 1;
    t.tm_mday = d;
    t.tm_hour = endOfDay ? 23 : 0;
    t.tm_min = endOfDay ? 59 : 0;
    t.tm_sec = endOfDay ? 59 : 0;
    t.tm_isdst = -1;
    time_t r = mktime(&t);
    if (r == (time_t)-1) {
        return (endOfDay ? Long_MAX_VALUE : 0);   /* ano fora do alcance do time_t de 32 bits */
    }
    return (int64_t)r * 1000;
}
