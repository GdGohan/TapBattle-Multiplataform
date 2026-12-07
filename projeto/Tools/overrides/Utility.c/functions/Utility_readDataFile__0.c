int8_t * Utility_readDataFile__0(Context * context, const char * str) {
    Log_e("Era 3", str);
    /* Mod ativo: dados essenciais (gamedata.pac, text00.pac, mk.bin...) vindos da pasta de dados do mod (java: Utility.modDataFile). */
    {
        File * modFile = Utility_modDataFile(str);
        if (modFile != NULL) {
            int8_t * modRes = Utility_getBytes(FileInputStream_new(modFile));
            free(modFile);
            if (modRes != NULL) return modRes;
        }
    }
    bool z = false;
    File * dataF = File_new(Context_getFilesDir(context));
    File * GameF = AndroidData_getFile(context, "");
    File * folder = (z ? dataF : GameF);
    File * target = File_new2(folder, str);
    int8_t * res = NULL;
    if (Str_eq(str, "save.bin")) {
        /* Java: if (!new File(folder, str).exists() && !copyFile(...)) writeDataFile(asset) */
        if (!File_exists(target)) {
            File * alt = File_new2((z ? GameF : dataF), str);
            if (!Utility_copyFile(alt, target)) {
                int8_t * def = Utility_getBytes(AssetManager_openIS(Context_getAssets(context), str));
                if (def != NULL) Utility_writeDataFile__0(context, str, def, z);
            }
            free(alt);
        }
        res = Utility_getBytes(FileInputStream_new(target));
    } else {
        bool fileType = (Str_endsWith(str, ".png") || Str_endsWith(str, ".bin"));
        if (((((!AndroidData_privatem) && (!AndroidData_assets)) || ((!Str_isEmpty(TCBManajer_slotprefix)) && Str_contains(str, TCBManajer_slotprefix))) || fileType)) {
            if ((!File_exists(target)) && fileType) {
                int8_t * def = Utility_getBytes(AssetManager_openIS(Context_getAssets(context), str));
                if (def != NULL) Utility_writeDataFile__0(context, str, def, z);
            }
            res = Utility_getBytes(FileInputStream_new(target));
        } else {
            res = Utility_getBytes(AssetManager_openIS(Context_getAssets(context), str));
        }
    }
    free(target); free(dataF); free(GameF);
    return res;
}
