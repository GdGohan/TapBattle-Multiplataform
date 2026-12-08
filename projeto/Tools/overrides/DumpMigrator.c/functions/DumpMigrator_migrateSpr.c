void DumpMigrator_migrateSpr(File * sprDir, File * packRoot, File * backupRoot, Result * r) {
    File * * files = File_listFiles(sprDir);
    if ((files == NULL)) {
        return;
    }
    J2C_sortPtrs((void **)(files), (int32_t)J2C_ALEN(files), (J2CCmpFn)DumpMigrator_anon2_compare, (void *)DumpMigrator_anon2_new(), J2C_K_STR);
    J2CList * pngs = J2CList_new();
    J2CList * bins = J2CList_new();
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
        File * f = files[j2c_iNone];
        {
        const char * l = Str_toLower(File_getName(f));
        if ((File_isFile(f) && Str_endsWith(l, ".png"))) {
            J2CList_add(pngs, (void *)(f));
        } else if ((File_isFile(f) && Str_endsWith(l, ".bin.txt"))) {
            J2CList_add(bins, (void *)(f));
        }
        }
    }
    if ((J2CList_size(bins) == 0)) {
        return;
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(bins); j2c_iNone++) {
        File * bin = (File *)J2CList_get(bins, j2c_iNone);
        {
        File * tmp = File_new2(sprDir, ".migrar_tmp");
        {
            J2CExFrame j2c_tf1;
            volatile int j2c_tr1 = 0;
            static const int32_t j2c_tc1[] = { J2C_EX_Throwable, J2C_EX_Throwable };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 2);
            if (setjmp(j2c_tf1.jb) == 0) {
                DumpMigrator_deleteTree(tmp);
                File_mkdirs(tmp);
                for (int32_t i = 0; (i < J2CList_size(pngs)); (i++)) {
                    {
                    DumpMigrator_writeAll(File_new2(tmp, Str_format("%03d.png", (int64_t)(i))), DumpMigrator_readAll(((File *)(J2CList_get(pngs, i)))));
                    }
                }
                int8_t * legacyBin = SprBuilder_2_buildBinFromText__0(bin);
                int8_t * newText = SprExtractor_sprBinExtractor(legacyBin, tmp);
                DumpMigrator_backupFile(bin, packRoot, backupRoot);
                DumpMigrator_writeAll(bin, newText);
                (r->converted++);
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                    void * t = j2c_te1;
                    (void)t;
                    (r->failed++);
                    J2CList_add(r->messages, (void *)(J2C_strkeep(J2C_concat(J2C_concat(J2C_concat(J2C_concat(File_getName(sprDir), "/"), File_getName(bin)), ": "), J2C_ex_toString(t)))));
                    DumpMigrator_log(J2C_concat(J2C_concat(J2C_concat("[DumpMigrator] falhou spr ", File_getAbsolutePath(bin)), ": "), J2C_ex_toString(t)));
                } else {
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
    }
}
