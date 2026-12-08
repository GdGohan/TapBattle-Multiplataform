const char * BinExtractor_decodeExact(int8_t * chunk, Charset * cs) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_CharacterCodingException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            CharsetDecoder * dec = J2C_TODO("metodo de objeto sem tipo", "onUnmappableCharacter");
            const char * s = J2C_TODO("metodo de objeto sem tipo", "toString");
            const char * j2c_return_2 = (J2C_arrEquals(Str_getBytes(s), chunk, sizeof(*(Str_getBytes(s)))) ? s : NULL);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_CharacterCodingException)) {
                void * e = j2c_te1;
                (void)e;
                return NULL;
            }
        }
    }
}
