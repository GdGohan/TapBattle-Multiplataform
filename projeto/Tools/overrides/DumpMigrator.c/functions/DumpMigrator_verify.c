const char * DumpMigrator_verify(int32_t segKind, const char * folderPack, const char * fileName, int8_t * newText, int8_t * legacyBin) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int8_t * volatile rebuilt;
            File * tmp = File_createTempFile("mig", ".txt");
            {
                J2CExFrame j2c_tf2;
                volatile int j2c_tr2 = 0;
                static const int32_t j2c_tc2[] = { J2C_EX_Throwable };
                J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                if (setjmp(j2c_tf2.jb) == 0) {
                    DumpMigrator_writeAll(tmp, newText);
                    switch (segKind) {
                    case 0:
                    case 1:
                        (rebuilt = BinBuilder_build__0(tmp));
                        break;
                    case 2:
                        (rebuilt = PacBuilder_buildDacBinary__0(newText));
                        break;
                    default:
                        (rebuilt = CnvBuilder_build__0(folderPack, tmp));
                        break;
                    }
                    J2C_ex_pop(&j2c_tf2);
                } else {
                    void *j2c_te2 = j2c_tf2.exc;
                    {
                        File_delete(tmp);
                        j2c_tr2 = 1;
                        J2C_throw(j2c_te2);
                    }
                }
                if (!j2c_tr2) {
                    File_delete(tmp);
                }
            }
            if ((!J2C_arrEquals(rebuilt, legacyBin, sizeof(*(rebuilt))))) {
                {
                const char * j2c_return_3 = J2C_concat(J2C_concat(J2C_concat(J2C_concat("o binário compilado pelo formato novo DIFERE do antigo (", Str_valueOfI((int32_t)(J2C_ALEN(legacyBin)))), " → "), Str_valueOfI((int32_t)(J2C_ALEN(rebuilt)))), " bytes). Confira este arquivo; o original está no backup");
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
                }
            }
            const char * j2c_return_4 = NULL;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_4;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                return J2C_concat("não deu para conferir o round-trip: ", J2C_ex_toString(t));
            }
        }
    }
}
