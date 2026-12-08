void DumpMigrator_migrateText(File * f, File * dir, File * packRoot, const char * pac, const char * folderPack, File * backupRoot, Result * r) {
    const char * name = File_getName(f);
    const char * lower = Str_toLower(name);
    const char * base = Str_sub2(name, 0, (Str_len(name) - Str_len(".xxx.txt")));
    const char * text = J2C_strFromBytesCS(DumpMigrator_readAll(f), 0, 0x7FFFFFFF, "UTF-8");
    const char * pacFile = J2C_concat(pac, ".pac");
    int8_t * legacyBin;
    int32_t segKind;
    int32_t cnvType = 2;
    if (Str_endsWith(lower, ".dac.txt")) {
        {
        if (Str_eq("gamedata", folderPack)) {
            {
            (legacyBin = BinBuilder_2_build__1(text));
            (segKind = 0);
            (cnvType = 3);
            }
        } else if (Str_eq("text00", folderPack)) {
            {
            (legacyBin = Text00Builder_2_build__1(text));
            (segKind = 1);
            (cnvType = 3);
            }
        } else {
            {
            if (DumpMigrator_looksLikeNewDac(text)) {
                {
                DumpMigrator_markSkipped(r, name, "já parece estar no formato novo");
                return;
                }
            }
            (legacyBin = DumpMigrator_buildLegacyDac(text));
            (segKind = 2);
            }
        }
        }
    } else if (Str_endsWith(lower, ".bin.txt")) {
        {
        (legacyBin = BinBuilder_2_build__1(text));
        (segKind = 0);
        if ((Str_eq("gamedata", Str_toLower(pac)) || Str_eq("text00", Str_toLower(pac)))) {
            (cnvType = 3);
        }
        }
    } else {
        {
        (legacyBin = CnvBuilder_2_build__1(DumpMigrator_folderPackForCnv(folderPack, pac), text));
        (segKind = 3);
        }
    }
    File * tmp = File_new2(dir, ".migrar_tmp");
    DumpMigrator_deleteTree(tmp);
    File_mkdirs(tmp);
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            switch (segKind) {
            case 0:
                BinExtractor_process(pacFile, base, legacyBin, 0, J2C_ALEN(legacyBin), cnvType, tmp);
                break;
            case 1:
                Text00Extractor_process(pacFile, base, legacyBin, 0, J2C_ALEN(legacyBin), tmp);
                break;
            case 2:
                (DacExtractor_legacyExpanded = true);
                {
                    J2CExFrame j2c_tf2;
                    volatile int j2c_tr2 = 0;
                    static const int32_t j2c_tc2[] = { J2C_EX_Throwable };
                    J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                    if (setjmp(j2c_tf2.jb) == 0) {
                        DacExtractor_process(pacFile, base, legacyBin, 0, J2C_ALEN(legacyBin), cnvType, tmp);
                        J2C_ex_pop(&j2c_tf2);
                    } else {
                        void *j2c_te2 = j2c_tf2.exc;
                        {
                            (DacExtractor_legacyExpanded = false);
                            j2c_tr2 = 1;
                            J2C_throw(j2c_te2);
                        }
                    }
                    if (!j2c_tr2) {
                        (DacExtractor_legacyExpanded = false);
                    }
                }
                break;
            default:
                CnvExtractor_process(pacFile, base, legacyBin, 0, J2C_ALEN(legacyBin), cnvType, tmp);
                break;
            }
            File * volatile produced = File_new2(tmp, name);
            if ((!File_isFile(produced))) {
                {
                File * * outs = File_listFiles(tmp);
                if ((((outs != NULL) && (J2C_ALEN(outs) == 1)) && File_isFile(outs[0]))) {
                    (produced = outs[0]);
                } else {
                    if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)(J2C_concat("extrator não gerou ", name)))))) { J2C_ex_pop(&j2c_tf1); DumpMigrator_deleteTree(tmp); return; }   /* ninguem captura: sai como o Java (sem o crash) */
                }
                }
            }
            int8_t * newText = DumpMigrator_readAll(produced);
            DumpMigrator_backupFile(f, packRoot, backupRoot);
            DumpMigrator_backupCompiledSiblings(f, packRoot, backupRoot);
            File * target = File_new2(dir, File_getName(produced));
            DumpMigrator_writeAll(target, newText);
            if ((!Str_eq(File_getName(target), name))) {
                File_delete(f);
            }
            const char * warn = DumpMigrator_verify(segKind, folderPack, File_getName(target), newText, legacyBin);
            (r->converted++);
            if ((warn != NULL)) {
                {
                (r->divergent++);
                J2CList_add(r->messages, (void *)(J2C_strkeep(J2C_concat(J2C_concat(name, ": "), warn))));
                DumpMigrator_log(J2C_concat(J2C_concat(J2C_concat("[DumpMigrator] ", name), ": "), warn));
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            {
                DumpMigrator_deleteTree(tmp);
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            DumpMigrator_deleteTree(tmp);
        }
    }
}
