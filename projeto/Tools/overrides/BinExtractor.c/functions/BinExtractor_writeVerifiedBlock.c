void BinExtractor_writeVerifiedBlock(BufferedWriter * w, int8_t * data, int32_t pasta, int32_t hdat, int32_t xsize, int32_t ysize, int32_t size) {
    const char * volatile formatted = NULL;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_RuntimeException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            StringWriter * sw = J2C_TODO("new de classe externa", "StringWriter");
            BufferedWriter * tmp = BufferedWriter_new(sw);
            bool wrote = BinExtractor_writeFormatted(tmp, data, pasta, hdat, xsize, ysize);
            BufferedWriter_flush(tmp);
            if (wrote) {
                (formatted = j2c_virt_toString_0((void *)(sw)));
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_RuntimeException)) {
                void * e = j2c_te1;
                (void)e;
                (formatted = NULL);
            }
        }
    }
    if ((formatted != NULL)) {
        {
        const char * asBlock = J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("   $HDAT_", Str_valueOfI((int32_t)(hdat))), ":{$info:{$COL: "), Str_valueOfI((int32_t)(xsize))), ", $ROW: "), Str_valueOfI((int32_t)(ysize))), ", $SZ: &"), Str_format("%08X", (int64_t)(size))), "},\n"), formatted), "   },\n");
        int8_t * volatile rebuilt;
        {
            J2CExFrame j2c_tf2;
            static const int32_t j2c_tc2[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
            if (setjmp(j2c_tf2.jb) == 0) {
                (rebuilt = BinBuilder_buildHdatBlock(asBlock, xsize, ysize));
                J2C_ex_pop(&j2c_tf2);
            } else {
                void *j2c_te2 = j2c_tf2.exc;
                if (J2C_ex_is(j2c_te2, J2C_EX_Exception)) {
                    void * e = j2c_te2;
                    (void)e;
                    (rebuilt = NULL);
                }
            }
        }
        if (J2C_arrEquals(rebuilt, data, sizeof(*(rebuilt)))) {
            {
            BufferedWriter_write(w, formatted);
            return;
            }
        }
        BufferedWriter_write(w, "      // Formato detalhado deste HDAT não reproduz os bytes originais\n");
        BufferedWriter_write(w, "      // (tamanho/colunas diferentes do esperado) — gravado em $RAW para não perder dado.\n");
        }
    }
    BinExtractor_writeRaw(w, data, xsize);
}
