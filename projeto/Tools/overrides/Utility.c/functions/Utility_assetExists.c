/* Existe como asset empacotado? (Java: context.getAssets().open(str).close(), excecao -> false)
 * Os menus testam centenas de nomes (char00..89 x 3 arquivos, cartas, fundos): em PSP/3DS/Vita/Wii U/PS2 cada fopen no cartao custa ~10-15 ms.
 * Uma unica listagem da pasta (sem diferenciar maiusculas, como o FAT) responde a todos os testes; a pasta de assets e somente-leitura. */
static bool Utility_assetExists(Context * context, const char * str) {
    static char ** names; static int nn; static int listed;   /* listed: 0 ainda nao, 1 ok, -1 sem listagem (usa fopen) */
    if (context == NULL || str == NULL) {
        return false;
    }
    if (listed == 0) {
        names = AssetManager_list(Context_getAssets(context), "", &nn);
        listed = (names && nn > 0) ? 1 : -1;
    }
    if (listed > 0 && !strchr(str, '/')) {
        for (int i = 0; i < nn; i++) {
            const unsigned char * x = (const unsigned char *)names[i]; const unsigned char * y = (const unsigned char *)str;
            while (*x && *y && ((*x | 32) == (*y | 32) || *x == *y)) { x++; y++; }
            if (*x == 0 && *y == 0) return true;
        }
        return false;
    }
    FILE * f = AssetManager_open(Context_getAssets(context), str);
    if (f == NULL) {
        return false;
    }
    fclose(f);
    return true;
}
