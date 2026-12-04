/* Personagem substituido (files) que tambem existe em assets ja foi contado em countCharFilesInAssets. */
int32_t touhouflowerstap_countCharFiles(Context * context) {
    int32_t count = 0;
    File * dir = AndroidData_getFile(context, "");
    File * * files = (((dir != NULL) && File_isDirectory(dir)) ? File_listFiles(dir) : NULL);
    if (files == NULL) return 0;
    for (int32_t i = 0; i < (int32_t)J2C_ALEN(files); i++) {
        const char * name = File_getName(files[i]);
        if (!Str_contains(name, "chardemo")) continue;
        FILE * f = AndroidData_assets ? AssetManager_open(Context_getAssets(context), name) : NULL;
        if (f != NULL) fclose(f);
        else count++;
    }
    return count;
}
