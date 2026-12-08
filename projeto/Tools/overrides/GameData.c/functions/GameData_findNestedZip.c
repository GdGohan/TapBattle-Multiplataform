int8_t * GameData_findNestedZip(int8_t * outer, const char * sub) {
    const char * want = J2C_concat(sub, ".zip");
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = {  };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 0);
        if (setjmp(j2c_tf1.jb) == 0) {
            ZipInputStream * zis = ZipInputStream_new(ByteArrayInputStream_new(outer));
            ZipEntry * volatile e;
            while (((e = ZipInputStream_getNextEntry(zis)) != NULL)) {
                {
                if (ZipEntry_isDirectory(e)) {
                    continue;
                }
                const char * n = Str_toLower(Str_replace(ZipEntry_getName(e), '\\', '/'));
                if (Str_eq(n, want)) {
                    int8_t * j2c_return_2 = BuildBinary_readAllBytes(zis);
                    ZipInputStream_close(zis);
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_2;
                }
                }
            }
            ZipInputStream_close(zis);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
        }
    }
    return NULL;
}
