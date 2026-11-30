const char * TCBManajer_decodeWithFallback(int8_t * bytes) {
    /* Java: decodifica UTF-8 (fallback Shift_JIS). No PSP as strings C ja sao UTF-8:
     * copia os bytes ate o primeiro 0 (o buffer de SetString tem zeros no fim). */
    if (bytes == NULL) return "";
    return J2C_decodeUtf8OrSjis(bytes);
}
