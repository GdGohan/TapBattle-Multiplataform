int32_t * TCBManajer_$d2j$hex$83b9c161$decode_I(const char * src) {
    int8_t * d = TCBManajer_$d2j$hex$83b9c161$decode_B(src);
    int32_t n = d ? (J2C_ALEN(d) / 4) : 0;
    int32_t * data = J2C_NEWARR(int32_t, n);
    if (data != NULL && d != NULL) memcpy(data, d, (size_t)n * 4);
    return data;
}
