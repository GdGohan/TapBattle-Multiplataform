bool Utility_checkFile(Context * context, const char * str) {
    if (AndroidData_privatem) {
        return Utility_assetExists(context, str);
    }
    if (File_exists(AndroidData_getFile(context, str))) {
        return true;
    }
    /* mesma convencao de GameData_readPacBytes: com AndroidData_assets os .pac podem estar so nos assets (PSP/PC).
     * Sem isso CheckCharctorFiles dava falso para todos os personagens, cstatusCount ficava 0 e a selecao
     * de personagem dividia por zero (% cstatusCount). */
    return AndroidData_assets && Utility_assetExists(context, str);
}
