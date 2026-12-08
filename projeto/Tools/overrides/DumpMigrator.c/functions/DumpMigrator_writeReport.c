void DumpMigrator_writeReport(File * backupRoot, const char * pac, Result * r) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            File_mkdirs(backupRoot);
            J2CSB * sb = J2CSB_new();
            J2CSB_append(J2CSB_append(J2CSB_append(sb, "Migração do dump '"), pac), "' para o formato novo\n");
            J2CSB_append(J2CSB_append(sb, Result_toString(r)), "\n\n");
            for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(r->messages); j2c_iNone++) {
                const char * m = (const char *)J2CList_get(r->messages, j2c_iNone);
                J2CSB_appendC(J2CSB_append(sb, m), '\n');
            }
            DumpMigrator_writeAll(File_new2(backupRoot, "_relatorio_migracao.txt"), Str_getBytes(J2CSB_str(sb)));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * ignored = j2c_te1;
                (void)ignored;
            }
        }
    }
}
