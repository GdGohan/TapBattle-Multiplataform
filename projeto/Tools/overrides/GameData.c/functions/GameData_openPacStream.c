/* Abre o .pac como o GameData_readPacBytes (assets ou pasta do jogo) mas devolve o FILE*, sem ler tudo. NULL = nao existe. */
FILE *GameData_openPacStream(const char * str) {
    File * pacFile = AndroidData_getFile(Utility_activ, J2C_concat(str, ".pac"));
    if ((AndroidData_assets && (!File_exists(pacFile)))) {
        InputStream * is = AssetManager_openIS(Context_getAssets(Utility_activ), J2C_concat(str, ".pac"));
        return is ? is->fp : NULL;
    }
    return File_exists(pacFile) ? fopen(pacFile->path, "rb") : NULL;
}

