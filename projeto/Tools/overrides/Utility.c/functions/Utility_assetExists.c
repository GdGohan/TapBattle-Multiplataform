/* Existe como asset empacotado? (Java: context.getAssets().open(str).close(), excecao -> false) */
static bool Utility_assetExists(Context * context, const char * str) {
    if (context == NULL || str == NULL) {
        return false;
    }
    FILE * f = AssetManager_open(Context_getAssets(context), str);
    if (f == NULL) {
        return false;
    }
    fclose(f);
    return true;
}
