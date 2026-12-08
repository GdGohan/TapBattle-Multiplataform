Result * DumpMigrator_migrateIfNeeded(File * packFolder, const char * pacName) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if (((packFolder == NULL) || (!File_isDirectory(packFolder)))) {
                Result * j2c_return_2 = NULL;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            if ((HelpFolder_isHelp(packFolder) || Str_eq(DumpMigrator_BACKUP_DIR, File_getName(packFolder)))) {
                Result * j2c_return_3 = NULL;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
            }
            if (DumpMigrator_isCurrent(packFolder)) {
                Result * j2c_return_4 = NULL;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_4;
            }
            const char * volatile pac = ((pacName == NULL) ? File_getName(packFolder) : pacName);
            if (Str_endsWith(Str_toLower(pac), ".pac")) {
                (pac = Str_sub2(pac, 0, (Str_len(pac) - 4)));
            }
            File * backupRoot = File_new2(File_new2(File_getParentFile(packFolder), DumpMigrator_BACKUP_DIR), pac);
            Result * r = Result_new();
            DumpMigrator_migrateDir(packFolder, packFolder, pac, backupRoot, r);
            if ((r->failed == 0)) {
                DumpMigrator_markCurrent(packFolder);
            }
            if (((r->converted > 0) || (r->failed > 0))) {
                {
                DumpMigrator_log(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("[DumpMigrator] ", pac), ": "), Result_toString(r)), "  (backup: "), File_getAbsolutePath(backupRoot)), ")"));
                DumpMigrator_writeReport(backupRoot, pac, r);
                }
            }
            Result * j2c_return_5 = r;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_5;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                DumpMigrator_log(J2C_concat("[DumpMigrator] erro inesperado: ", J2C_ex_toString(t)));
                return NULL;
            }
        }
    }
}
