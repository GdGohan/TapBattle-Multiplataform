/* parcial: 0 TODO */
bool BinExtractor_roundTrips(const char * text, int8_t * data) {
    /* true se compilar este texto devolve exatamente os mesmos bytes. */
    int8_t * volatile rebuilt;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (rebuilt = BinBuilder_build__2(text));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            (void)j2c_te1;
            return false;
        }
    }
    if ((rebuilt == NULL)) {
        return false;
    }
    return ((J2C_ALEN(rebuilt) == J2C_ALEN(data)) && (memcmp(rebuilt, data, (size_t)J2C_ALEN(data)) == 0));
}
