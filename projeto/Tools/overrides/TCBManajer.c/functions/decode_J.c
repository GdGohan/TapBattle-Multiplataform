int64_t * TCBManajer_$d2j$hex$83b9c161$decode_J(const char * src) {
    int8_t * d = TCBManajer_$d2j$hex$83b9c161$decode_B(src);
    int32_t n = d ? (J2C_ALEN(d) / 8) : 0;
    int64_t * data = J2C_NEWARR(int64_t, n);
    if (data != NULL && d != NULL) memcpy(data, d, (size_t)n * 8);
    return data;
}
