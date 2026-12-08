const char * DacExtractor_fixedToPixels(int32_t v) {
    int64_t value = v;
    bool negative = value < 0;
    if (negative) value = -value;
    int64_t whole = value / 65536;
    int64_t remainder = value % 65536;
    J2CSB * out = J2CSB_new();
    if (negative) J2CSB_append(out, "-");
    J2CSB_appendI(out, whole);
    if (remainder != 0) {
        int64_t fraction = remainder * 152587890625LL;
        char digits[17];
        snprintf(digits, sizeof(digits), "%016lld", (long long)fraction);
        int32_t end = 16;
        while (end > 0 && digits[end - 1] == '0') end--;
        digits[end] = 0;
        J2CSB_appendC(out, '.');
        J2CSB_append(out, digits);
    }
    return J2C_strkeep(J2CSB_str(out));
}
