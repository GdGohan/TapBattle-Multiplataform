int32_t ModLoader_scan(Context * ctx) {
    J2CList * list = J2CList_new();
    ModEntry * baseMod = ModEntry_new();
    (baseMod->id = "");
    (baseMod->name = J2C_strkeep(ModLoader_tr("Jogo base", "Base game")));
    (baseMod->desc = J2C_strkeep(ModLoader_tr("Sem mod: os arquivos do jogo", "No mod: the game's own files")));
    (baseMod->icon = AndroidData_getBaseFile(ctx, ModLoader_DEFAULT_ICON));
    J2CList_add(list, (void *)(baseMod));
    int32_t volatile count = 0;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            File * * kids = File_listFiles(AndroidData_getBaseFile(ctx, "Mods"));
            if ((kids != NULL)) {
                {
                J2C_sortPtrs((void **)(kids), (int32_t)J2C_ALEN(kids), (J2CCmpFn)ModLoader_anon1_compare, (void *)ModLoader_anon1_new(), J2C_K_STR);
                for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(kids); j2c_iNone++) {
                    File * k = kids[j2c_iNone];
                    {
                    if (((!File_isDirectory(k)) || Str_startsWith(File_getName(k), "."))) {
                        continue;
                    }
                    J2CList_add(list, (void *)(ModLoader_readMod(ctx, k)));
                    (count++);
                    }
                }
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                LogUtil_log(J2C_concat("ModLoader.scan: ", J2C_ex_toString(t)));
            }
        }
    }
    (ModLoader_mods = list);
    return count;
}
