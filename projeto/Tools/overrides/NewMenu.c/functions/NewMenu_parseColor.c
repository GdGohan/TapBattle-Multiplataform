int32_t NewMenu_parseColor(const char * volatile v, int32_t def) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (v = Str_trim(v));
            if (Str_startsWith(v, "#")) {
                int32_t j2c_return_2 = Color_parseColor(v, NULL);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            const char * * p = Str_split(v, ",");
            if ((J2C_ALEN(p) >= 3)) {
                {
                int32_t r = ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(p[0])), (int32_t)(10))));
                int32_t g = ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(p[1])), (int32_t)(10))));
                int32_t b = ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(p[2])), (int32_t)(10))));
                int32_t a = ((J2C_ALEN(p) >= 4) ? ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(p[3])), (int32_t)(10)))) : 255);
                int32_t j2c_return_3 = (int32_t)Color_argb(a, r, g, b);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * ignored = j2c_te1;
                (void)ignored;
            }
        }
    }
    return def;
}
