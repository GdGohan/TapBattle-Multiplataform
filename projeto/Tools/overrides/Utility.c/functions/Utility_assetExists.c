/* Existe como asset empacotado? (Java: context.getAssets().open(str).close(), excecao -> false)
 * Os menus testam centenas de nomes (char00..89 x 3 arquivos, cartas, fundos): em PSP/3DS/Vita/Wii U/PS2 cada fopen no cartao custa ~10-15 ms.
 * Uma unica listagem da pasta (ordenada, sem diferenciar maiusculas) responde a todos os testes; a pasta de assets e somente-leitura. */
static int Utility_assetCmp(const void * a, const void * b) {
    const unsigned char * x = *(const unsigned char * const *)a; const unsigned char * y = *(const unsigned char * const *)b;
    for (; *x && *y; x++, y++) { int cx = (*x >= 'A' && *x <= 'Z') ? *x + 32 : *x, cy = (*y >= 'A' && *y <= 'Z') ? *y + 32 : *y; if (cx != cy) return cx - cy; }
    return (int)*x - (int)*y;
}
static bool Utility_assetExists(Context * context, const char * str) {
    static char ** names; static int nn; static int listed;   /* listed: 0 ainda nao, 1 ok, -1 sem listagem (usa fopen) */
    if (context == NULL || str == NULL) {
        return false;
    }
    if (listed == 0) {
        names = AssetManager_list(Context_getAssets(context), "", &nn);
        listed = (names && nn > 0) ? 1 : -1;
        if (listed > 0) qsort(names, (size_t)nn, sizeof *names, Utility_assetCmp);
    }
    if (listed > 0 && !strchr(str, '/')) {
        return bsearch(&str, names, (size_t)nn, sizeof *names, Utility_assetCmp) != NULL;
    }
    FILE * f = AssetManager_open(Context_getAssets(context), str);
    if (f == NULL) {
        return false;
    }
    fclose(f);
    return true;
}
