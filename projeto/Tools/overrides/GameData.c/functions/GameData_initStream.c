/* Decodifica o .pac em fluxo: le a tabela e, para cada entrada, so os bytes dela (num mini-pac de 1 entrada).
 * O pico de RAM cai de "tamanho do .pac" (ate ~10 MB em char01) para "maior entrada" (<= ~1 MB). Devolve -1 se o arquivo nao
 * serve para fluxo (zip, criptografado, curto): o chamador volta ao caminho antigo. */
int GameData_initStream(GameData *self, GlobalWork * globalWork, FILE * fp, int32_t i, int32_t i2) {
    uint8_t h[8];
    if (fread(h, 1, 8, fp) != 8) return -1;
    if (memcmp(h, "gdgohan", 7) == 0 || (h[0] == 'P' && h[1] == 'K')) return -1;     /* criptografado / zip */
    int32_t count = h[0] | (h[1] << 8);
    if (count <= 0 || count > 4096) return -1;
    fseek(fp, 0, SEEK_END); long total = ftell(fp);
    uint8_t * tab = (uint8_t *)malloc((size_t)count * 16);
    if (!tab) return -1;
    fseek(fp, 2, SEEK_SET);
    if (fread(tab, 16, (size_t)count, fp) != (size_t)count) { free(tab); return -1; }
    long base = 2 + (long)count * 16;
    for (int32_t e = 0; e < count; e++) {                                            /* valida antes de mexer no GameData */
        const uint8_t * t = tab + e * 16;
        uint32_t off = t[0] | (t[1] << 8) | (t[2] << 16) | ((uint32_t)t[3] << 24), sz = t[4] | (t[5] << 8) | (t[6] << 16) | ((uint32_t)t[7] << 24);
        if ((long)off < 0 || (long)sz < 0 || base + (long)off + (long)sz > total) { free(tab); return -1; }
    }
    GameData_Dispose(self, globalWork);
    int rc = 1;
    for (int32_t e = 0; e < count && rc == 1; e++) {
        const uint8_t * t = tab + e * 16;
        uint32_t off = t[0] | (t[1] << 8) | (t[2] << 16) | ((uint32_t)t[3] << 24), sz = t[4] | (t[5] << 8) | (t[6] << 16) | ((uint32_t)t[7] << 24);
        if (t[8] == 's' && t[9] == 'p' && t[10] == 'r' && (i2 & 32) == 0) {
            /* sprite: le a secao direto no array que o SpriteData recebe (o caminho do mini-pac copiava de novo: pico 2x o tamanho,
             * o que estourava o heap do DSi com a secao de ~2 MB do demo_08). */
            int8_t * sec = J2C_NEWARR(int8_t, (int32_t)sz);
            if (!sec) { rc = 0; break; }
            fseek(fp, base + (long)off, SEEK_SET);
            if (sz > 0 && fread(sec, 1, sz, fp) != sz) { J2C_arrfree(sec); rc = 0; break; }
            if (self->sprite != NULL) { SpriteData_Dispose(self->sprite, globalWork); self->sprite = NULL; }
            self->sprite = SpriteData_new();
            self->sprite->id = self->id;
            SpriteData_Init__1(self->sprite, globalWork, sec);
            if (!self->sprite->keepsSource) J2C_arrfree(sec);
            continue;
        }
        int8_t * mini = J2C_NEWARR(int8_t, 18 + (int32_t)sz);
        if (!mini) { rc = 0; break; }
        mini[0] = 1; mini[1] = 0;                                                    /* count = 1 */
        memset(mini + 2, 0, 4);                                                      /* offset = 0 */
        mini[6] = (int8_t)(sz & 255); mini[7] = (int8_t)((sz >> 8) & 255); mini[8] = (int8_t)((sz >> 16) & 255); mini[9] = (int8_t)((sz >> 24) & 255);
        memcpy(mini + 10, t + 8, 8);                                                 /* tipo + reservado, iguais ao original */
        fseek(fp, base + (long)off, SEEK_SET);
        if (sz > 0 && fread(mini + 18, 1, sz, fp) != sz) { J2C_arrfree(mini); rc = 0; break; }
        if (!GameData_InitNoDispose(self, globalWork, mini, i, i2)) rc = 0;          /* ja faz Dispose em falha */
        J2C_arrfree(mini);
    }
    free(tab);
    return rc;
}

