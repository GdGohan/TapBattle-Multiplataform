int32_t PacBuilder_descobrirAnoCount(int8_t * bytes) {
    const char * s = Str_fromBytes(bytes);
    Matcher * m = J2C_TODO("metodo de objeto sem tipo", "matcher");
    int32_t max = (-1);
    while (Matcher_find(m)) {
        {
        int32_t v = ((int32_t)(strtol((const char *)(Matcher_group(m, 1)), NULL, (int)(10))));
        if ((v > max)) {
            (max = v);
        }
        }
    }
    return ((max < 0) ? 0 : (max + 1));
}
