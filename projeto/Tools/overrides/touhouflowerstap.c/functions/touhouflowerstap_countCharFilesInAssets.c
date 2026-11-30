int32_t touhouflowerstap_countCharFilesInAssets(Context * context) {
    int32_t count = 0;
    /* J2C_REVIEW: try/catch aproximado */
    const char * * files = AssetManager_listJ(Context_getAssets(context), "");
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
        const char * file = files[j2c_iNone];
        {
        if (((AndroidData_privatem || AndroidData_assets) && Str_contains(file, "chardemo"))) {   /* ext.o.a (reflexao) nao existe no port */
            {
            (count++);
            }
        }
        }
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
    return count;
}
