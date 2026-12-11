const char * GdtExtractor_decodeSJIS(int8_t * data, int32_t pos, int32_t len) {
    return J2C_sjisToUtf8(data, pos, len);   /* Java: new String(data, pos, len, "Shift_JIS") */
}
