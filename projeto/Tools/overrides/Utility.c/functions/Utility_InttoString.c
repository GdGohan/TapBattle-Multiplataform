const char * Utility_InttoString(int32_t i, int32_t i2) {
    /* Java: String.format("%0" + i + "d", abs(i2)) com "-" na frente se negativo. Ignorar a largura gerava
     * "se_0"/"bgm_0" em vez de "se_000"/"bgm_00": os .ogg nao eram achados. */
    char *d = J2C_strslot(); int64_t a = i2 < 0 ? -(int64_t)i2 : (int64_t)i2;
    if (i < 1) i = 1; if (i > 40) i = 40;
    snprintf(d, J2C_STR_CAP, "%s%0*lld", i2 < 0 ? "-" : "", (int)i, (long long)a);
    return d;
}
