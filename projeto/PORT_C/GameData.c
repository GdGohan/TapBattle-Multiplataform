/* j2c v4: GameData */
#include "j2c_all.h"

bool GameData_InitNoDispose(GameData *self, GlobalWork * globalWork, int8_t * bArr, int32_t i, int32_t i2);
int GameData_initStream(GameData *self, GlobalWork * globalWork, FILE * fp, int32_t i, int32_t i2);
FILE *GameData_openPacStream(const char * str);

/* Copia do GameData_Init__0 sem o Dispose inicial: decodifica as entradas de um mini-pac (uma por vez). Gerada por
 * Tools/make_stream_override.py; regenere se mudar GameData.java. */
bool GameData_InitNoDispose(GameData *self, GlobalWork * globalWork, int8_t * bArr, int32_t i, int32_t i2) {
    if (false) {
        {
        GameData_Dispose(self, globalWork);
        if ((bArr == NULL)) {
            {
            return false;
            }
        }
        int32_t i3 = ((bArr[0] & 255) | ((bArr[1] & 255) << 8));
        for (int32_t i4 = 0; (i4 < i3); (i4++)) {
            {
            int32_t i5 = ((i4 << 4) + 2);
            int8_t b = bArr[(i5 + 4)];
            int8_t b2 = bArr[(i5 + 5)];
            int8_t b3 = bArr[(i5 + 6)];
            int8_t b4 = bArr[(i5 + 7)];
            int8_t b5 = bArr[i5];
            int8_t b6 = bArr[(i5 + 1)];
            int8_t b7 = bArr[(i5 + 2)];
            int8_t b8 = bArr[(i5 + 3)];
            int32_t i6 = (i5 + 8);
            if ((!j2c_virt_decodeData_7((void *)(self), globalWork, bArr, ((((((b5 & 255) | ((b6 & 255) << 8)) | ((b7 & 255) << 16)) | ((b8 & 255) << 24)) + (i3 << 4)) + 2), ((((b & 255) | ((b2 & 255) << 8)) | ((b3 & 255) << 16)) | ((b4 & 255) << 24)), (((((bArr[i6] & 255) << 24) | ((bArr[(i6 + 1)] & 255) << 16)) | ((bArr[(i6 + 2)] & 255) << 8)) | (bArr[(i6 + 3)] & 255)), i, i2))) {
                {
                return false;
                }
            }
            }
        }
        return true;
        }
    }
    int8_t * bArr2;
    if ((bArr == NULL)) {
        {
        return false;
        }
    }
    int32_t i3 = ((bArr[0] & 255) + ((bArr[1] & 255) << 8));
    for (int32_t i4 = 0; (i4 < i3); (i4++)) {
        {
        int32_t i5 = ((i4 << 4) + 2);
        int32_t i6 = ((((bArr[i5] & 255) + ((bArr[(i5 + 1)] & 255) << 8)) + ((bArr[(i5 + 2)] & 255) << 16)) + ((bArr[(i5 + 3)] & 255) << 24));
        int32_t i7 = ((((bArr[(i5 + 4)] & 255) + ((bArr[(i5 + 5)] & 255) << 8)) + ((bArr[(i5 + 6)] & 255) << 16)) + ((bArr[(i5 + 7)] & 255) << 24));
        int32_t i8 = (((i3 << 4) + 2) + i6);
        int32_t i9 = (i5 + 8);
        if (GameData_isTextureEntry(bArr, i9, i8, i7)) {
            {
            if (((i2 & 1) == 0)) {
                {
                AndroidGLTexture * androidGLTexture = AndroidGLTexture_new__1();
                AndroidGLTexture_loadTexture__3(androidGLTexture, globalWork->gl, bArr, i8, i7, true, self->id);
                J2CList_add(self->imageList, (void *)(androidGLTexture));
                }
            } else {
                {
                continue;
                }
            }
            }
        } else if ((((bArr[i9] == 97) && (bArr[(i9 + 1)] == 99)) && (bArr[(i9 + 2)] == 116))) {
            {
            if (((i2 & 2) != 0)) {
                {
                continue;
                }
            } else if ((i != 1)) {
                {
                (self->data[1] = NULL);
                (self->data[1] = J2C_NEWARR(int8_t, i7));
                J2C_arraycopy(bArr, i8, self->data[1], 0, i7, sizeof(*(self->data[1])));
                }
            } else if ((!j2c_virt_binCnv_3((void *)(self), bArr, i8, i7))) {
                {
                GameData_Dispose(self, globalWork);
                return false;
                }
            }
            }
        } else if ((((bArr[i9] == 98) && (bArr[(i9 + 1)] == 105)) && (bArr[(i9 + 2)] == 110))) {
            {
            if (((i2 & 4) != 0)) {
                {
                continue;
                }
            } else if ((i != 2)) {
                {
                (self->data[2] = NULL);
                (self->data[2] = J2C_NEWARR(int8_t, i7));
                J2C_arraycopy(bArr, i8, self->data[2], 0, i7, sizeof(*(self->data[2])));
                }
            } else if ((!j2c_virt_binCnv_3((void *)(self), bArr, i8, i7))) {
                {
                GameData_Dispose(self, globalWork);
                return false;
                }
            }
            }
        } else if ((((bArr[i9] == 99) && (bArr[(i9 + 1)] == 110)) && (bArr[(i9 + 2)] == 118))) {
            {
            if (((i2 & 8) != 0)) {
                {
                continue;
                }
            } else if ((i != 0)) {
                {
                (self->data[0] = NULL);
                (self->data[0] = J2C_NEWARR(int8_t, i7));
                J2C_arraycopy(bArr, i8, self->data[0], 0, i7, sizeof(*(self->data[0])));
                }
            } else if ((!j2c_virt_binCnv_3((void *)(self), bArr, i8, i7))) {
                {
                GameData_Dispose(self, globalWork);
                return false;
                }
            }
            }
        } else if ((((bArr[i9] == 100) && (bArr[(i9 + 1)] == 97)) && (bArr[(i9 + 2)] == 99))) {
            {
            if (((i2 & 16) != 0)) {
                {
                continue;
                }
            } else if ((i != 3)) {
                {
                (self->data[3] = NULL);
                (self->data[3] = J2C_NEWARR(int8_t, i7));
                J2C_arraycopy(bArr, i8, self->data[3], 0, i7, sizeof(*(self->data[3])));
                }
            } else if ((!j2c_virt_binCnv_3((void *)(self), bArr, i8, i7))) {
                {
                GameData_Dispose(self, globalWork);
                return false;
                }
            }
            }
        } else if ((((bArr[i9] == 115) && (bArr[(i9 + 1)] == 112)) && (bArr[(i9 + 2)] == 114))) {
            {
            if ((((i2 & 32) == 0) && ((bArr2 = J2C_NEWARR(int8_t, i7)) != NULL))) {
                {
                J2C_arraycopy(bArr, i8, bArr2, 0, i7, sizeof(*(bArr2)));
                if ((self->sprite != NULL)) {
                    {
                    SpriteData_Dispose(self->sprite, globalWork);
                    (self->sprite = NULL);
                    }
                }
                (self->sprite = SpriteData_new());
                (self->sprite->id = self->id);
                SpriteData_Init__1(self->sprite, globalWork, bArr2);
                if (!self->sprite->keepsSource) J2C_arrfree(bArr2);   /* copia temporaria da secao spr: o SpriteData ja copiou o bin e subiu as texturas */
                }
            }
            }
        } else if (((((bArr[i9] == 119) && (bArr[(i9 + 1)] == 97)) && (bArr[(i9 + 2)] == 118)) && ((i2 & 64) == 0))) {
            {
            (self->sound[self->iSoundCount] = NULL);
            (self->sound[self->iSoundCount] = J2C_NEWARR(int8_t, i7));
            if ((self->sound[self->iSoundCount] != NULL)) {
                {
                J2C_arraycopy(bArr, i8, self->sound[self->iSoundCount], 0, i7, sizeof(*(self->sound[self->iSoundCount])));
                (self->iSoundCount++);
                }
            }
            }
        }
        }
    }
    return true;
}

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


/* Abre o .pac como o GameData_readPacBytes (assets ou pasta do jogo) mas devolve o FILE*, sem ler tudo. NULL = nao existe. */
FILE *GameData_openPacStream(const char * str) {
    File * pacFile = AndroidData_getFile(Utility_activ, J2C_concat(str, ".pac"));
    if ((AndroidData_assets && (!File_exists(pacFile)))) {
        InputStream * is = AssetManager_openIS(Context_getAssets(Utility_activ), J2C_concat(str, ".pac"));
        return is ? is->fp : NULL;
    }
    return File_exists(pacFile) ? fopen(pacFile->path, "rb") : NULL;
}



int32_t GameData_SOUND_MAX;
int32_t GameData_TYPE_ACT;
int32_t GameData_TYPE_BIN;
int32_t GameData_TYPE_CNV;
int32_t GameData_TYPE_DAC;
int32_t GameData_TYPE_MAX;
J2CList * GameData_obj;
J2CList * GameData_mtl;
J2CList * GameData_obj2;
J2CList * GameData_mtl2;
GameData * GameData_temp;
SpriteData * GameData_temp2;
int8_t * GameData_key1;
int8_t * GameData_key2;
void GameData___init(GameData *self) {
    if (!self) return;
}

GameData *GameData_new(void) {
    GameData *self = (GameData *)J2C_OBJECT_CALLOC(1, sizeof(GameData));
    if (!self) return NULL;
    self->__cls = GameData_CLSID;
    self->data = J2C_NEWARR2(int8_t *, 4, 0);
    self->iSoundCount = 0;
    self->imageList = J2CList_new();
    self->piGameData = NULL;
    self->fmtArr = NULL;
    self->fmtVal = false;
    self->piGameDataPos = NULL;
    self->piGameDataXSize = NULL;
    self->piGameDataYSize = NULL;
    self->sound = J2C_NEWARR2(int8_t *, 30, 0);
    self->sprite = NULL;
    self->models = J2CList_new();
    self->id = (-1);
    self->imglistsize = 0;
    self->newimglistsize = 0;
    GameData___init(self);
    return self;
}

/* completo: 0 TODO */
bool GameData_isExpandedTime(GameData *self) {
    int8_t * d = self->data[GameData_TYPE_DAC];
    if ((d != self->fmtArr)) {
        {
        (self->fmtArr = d);
        int32_t n = ((d == NULL) ? 0 : J2C_ALEN(d));
        (self->fmtVal = (((((n >= 4) && (d[(n - 4)] == 't')) && (d[(n - 3)] == 'f')) && (d[(n - 2)] == 'm')) && (d[(n - 1)] == 2)));
        }
    }
    return self->fmtVal;
}

/* completo: 0 TODO */
bool GameData_isGIF(int8_t * data) {
    return FormatDetector_isGIF(data);
}

/* completo: 0 TODO */
bool GameData_isAPNG(int8_t * data) {
    return FormatDetector_isAPNG(data);
}

/* completo: 0 TODO */
bool GameData_isVideo(int8_t * data) {
    return FormatDetector_isVideo__1(data);
}

/* completo: 0 TODO */
bool GameData_isTexture(int8_t * data) {
    return FormatDetector_isTexture__1(data);
}

/* completo: 0 TODO */
bool GameData_isTextureEntry(int8_t * b, int32_t tag, int32_t off, int32_t len) {
    if ((((((tag >= 0) && ((tag + 2) < J2C_ALEN(b))) && (b[tag] == 112)) && (b[(tag + 1)] == 110)) && (b[(tag + 2)] == 103))) {
        return true;
    }
    return FormatDetector_isTexture__2(b, off, len);
}

/* completo: 0 TODO */
bool GameData_binCnv__0(GameData *self, int8_t * bArr, int32_t i, int32_t i2) {
    GameData_releaseTables(self);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (self->piGameData = J2C_NEWARR(int16_t, i2));
    for (int32_t i3 = 0; (i3 < i2); (i3++)) {
        {
        (self->piGameData[i3] = ((int16_t)((bArr[(i + i3)] & 255))));
        }
    }
    int32_t i4 = ((self->piGameData[1] << 8) | self->piGameData[0]);
    (self->piGameDataPos = J2C_NEWARR(int32_t, i4));
    (self->piGameDataXSize = J2C_NEWARR(int32_t, i4));
    (self->piGameDataYSize = J2C_NEWARR(int32_t, i4));
    for (int32_t i5 = 0; (i5 < i4); (i5++)) {
        {
        int32_t i6 = ((i5 * 8) + 2);
        (self->piGameDataPos[i5] = ((((self->piGameData[(i6 + 3)] << 24) | (self->piGameData[(i6 + 2)] << 16)) | (self->piGameData[(i6 + 1)] << 8)) | self->piGameData[(i6 + 0)]));
        int32_t i7 = (i6 + 4);
        (self->piGameDataXSize[i5] = ((self->piGameData[(i7 + 1)] << 8) | self->piGameData[(i7 + 0)]));
        int32_t i8 = (i7 + 2);
        (self->piGameDataYSize[i5] = ((self->piGameData[(i8 + 1)] << 8) | self->piGameData[(i8 + 0)]));
        }
    }
    return true;
}

/* completo: 0 TODO */
bool GameData_binCnv__1(GameData *self, int32_t i, int8_t * bArr, int32_t i2, int32_t i3) {
    GameData_releaseTables(self);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (self->piGameData = J2C_NEWARR(int16_t, i3));
    for (int32_t i4 = 0; (i4 < i3); (i4++)) {
        {
        (self->piGameData[i4] = ((int16_t)((bArr[(i2 + i4)] & 255))));
        }
    }
    int32_t i5 = (self->piGameData[0] | (self->piGameData[1] << 8));
    (self->piGameDataPos = J2C_NEWARR(int32_t, i5));
    (self->piGameDataXSize = J2C_NEWARR(int32_t, i5));
    (self->piGameDataYSize = J2C_NEWARR(int32_t, i5));
    for (int32_t i6 = 0; (i6 < i5); (i6++)) {
        {
        int32_t i7 = ((i6 << 3) + 2);
        (self->piGameDataPos[i6] = ((((self->piGameData[(i7 + 3)] << 24) | (self->piGameData[(i7 + 2)] << 16)) | (self->piGameData[(i7 + 1)] << 8)) | self->piGameData[i7]));
        int32_t i8 = (i7 + 4);
        (self->piGameDataXSize[i6] = ((self->piGameData[(i8 + 1)] << 8) | self->piGameData[i8]));
        int32_t i9 = (i8 + 2);
        (self->piGameDataYSize[i6] = (self->piGameData[i9] | (self->piGameData[(i9 + 1)] << 8)));
        }
    }
    return true;
}

/* completo: 0 TODO */
void GameData_releaseTables(GameData *self) {
    Utility_freeArray(self->piGameData);
    Utility_freeArray(self->piGameDataPos);
    Utility_freeArray(self->piGameDataXSize);
    Utility_freeArray(self->piGameDataYSize);
    (self->piGameData = NULL);
    (self->piGameDataPos = NULL);
    (self->piGameDataXSize = NULL);
    (self->piGameDataYSize = NULL);
}

/* completo: 0 TODO */
void GameData_Dispose(GameData *self, GlobalWork * globalWork) {
    GameData_releaseTables(self);
    if ((self->sprite != NULL)) {
        {
        SpriteData_Dispose(self->sprite, globalWork);
        (self->sprite = NULL);
        }
    }
    for (int32_t i = 0; (i < J2C_ALEN(self->data)); (i++)) {
        {
        (self->data[i] = NULL);
        }
    }
    for (int32_t i2 = 0; (i2 < J2CList_size(self->imageList)); (i2++)) {
        {
        AndroidGLTexture_Dispose(((AndroidGLTexture *)(J2CList_get(self->imageList, i2))), globalWork->gl);
        }
    }
    J2CList_clear(self->imageList);
    (self->iSoundCount = 0);
    for (int32_t i3 = 0; (i3 < J2C_ALEN(self->sound)); (i3++)) {
        {
        (self->sound[i3] = NULL);
        }
    }
    J2CList_clear(self->models);
    (GameData_temp = NULL);
}

/* completo: 0 TODO */
bool GameData_Init__0(GameData *self, GlobalWork * globalWork, int8_t * bArr, int32_t i, int32_t i2) {
    if (false) {
        {
        GameData_Dispose(self, globalWork);
        if ((bArr == NULL)) {
            {
            return false;
            }
        }
        int32_t i3 = ((bArr[0] & 255) | ((bArr[1] & 255) << 8));
        for (int32_t i4 = 0; (i4 < i3); (i4++)) {
            {
            int32_t i5 = ((i4 << 4) + 2);
            int8_t b = bArr[(i5 + 4)];
            int8_t b2 = bArr[(i5 + 5)];
            int8_t b3 = bArr[(i5 + 6)];
            int8_t b4 = bArr[(i5 + 7)];
            int8_t b5 = bArr[i5];
            int8_t b6 = bArr[(i5 + 1)];
            int8_t b7 = bArr[(i5 + 2)];
            int8_t b8 = bArr[(i5 + 3)];
            int32_t i6 = (i5 + 8);
            if ((!j2c_virt_decodeData_7((void *)(self), globalWork, bArr, ((((((b5 & 255) | ((b6 & 255) << 8)) | ((b7 & 255) << 16)) | ((b8 & 255) << 24)) + (i3 << 4)) + 2), ((((b & 255) | ((b2 & 255) << 8)) | ((b3 & 255) << 16)) | ((b4 & 255) << 24)), (((((bArr[i6] & 255) << 24) | ((bArr[(i6 + 1)] & 255) << 16)) | ((bArr[(i6 + 2)] & 255) << 8)) | (bArr[(i6 + 3)] & 255)), i, i2))) {
                {
                return false;
                }
            }
            }
        }
        return true;
        }
    }
    int8_t * bArr2;
    GameData_Dispose(self, globalWork);
    (self->keepsSource = false);
    if ((bArr == NULL)) {
        {
        return false;
        }
    }
    int32_t i3 = ((bArr[0] & 255) + ((bArr[1] & 255) << 8));
    if ((((i3 << 4) + 2) > J2C_ALEN(bArr))) {
        return false;
    }
    for (int32_t i4 = 0; (i4 < i3); (i4++)) {
        {
        int32_t i5 = ((i4 << 4) + 2);
        int32_t i6 = ((((bArr[i5] & 255) + ((bArr[(i5 + 1)] & 255) << 8)) + ((bArr[(i5 + 2)] & 255) << 16)) + ((bArr[(i5 + 3)] & 255) << 24));
        int32_t i7 = ((((bArr[(i5 + 4)] & 255) + ((bArr[(i5 + 5)] & 255) << 8)) + ((bArr[(i5 + 6)] & 255) << 16)) + ((bArr[(i5 + 7)] & 255) << 24));
        int32_t i8 = (((i3 << 4) + 2) + i6);
        int32_t i9 = (i5 + 8);
        if ((((((i6 < 0) || (i7 < 0)) || (i8 < 0)) || (i7 > J2C_ALEN(bArr))) || (i8 > (J2C_ALEN(bArr) - i7)))) {
            return false;
        }
        if (GameData_isTextureEntry(bArr, i9, i8, i7)) {
            {
            if (((i2 & 1) == 0)) {
                {
                if (FormatDetector_isVideo__0(FormatDetector_detect__1(bArr, i8, i7))) {
                    (self->keepsSource = true);
                }
                AndroidGLTexture * androidGLTexture = AndroidGLTexture_new__1();
                AndroidGLTexture_loadTexture__3(androidGLTexture, globalWork->gl, bArr, i8, i7, true, self->id);
                J2CList_add(self->imageList, (void *)(androidGLTexture));
                }
            } else {
                {
                continue;
                }
            }
            }
        } else if ((((bArr[i9] == 97) && (bArr[(i9 + 1)] == 99)) && (bArr[(i9 + 2)] == 116))) {
            {
            if (((i2 & 2) != 0)) {
                {
                continue;
                }
            } else if ((i != 1)) {
                {
                (self->data[1] = NULL);
                (self->data[1] = J2C_NEWARR(int8_t, i7));
                J2C_arraycopy(bArr, i8, self->data[1], 0, i7, sizeof(*(self->data[1])));
                }
            } else if ((!j2c_virt_binCnv_3((void *)(self), bArr, i8, i7))) {
                {
                GameData_Dispose(self, globalWork);
                return false;
                }
            }
            }
        } else if ((((bArr[i9] == 98) && (bArr[(i9 + 1)] == 105)) && (bArr[(i9 + 2)] == 110))) {
            {
            if (((i2 & 4) != 0)) {
                {
                continue;
                }
            } else if ((i != 2)) {
                {
                (self->data[2] = NULL);
                (self->data[2] = J2C_NEWARR(int8_t, i7));
                J2C_arraycopy(bArr, i8, self->data[2], 0, i7, sizeof(*(self->data[2])));
                }
            } else if ((!j2c_virt_binCnv_3((void *)(self), bArr, i8, i7))) {
                {
                GameData_Dispose(self, globalWork);
                return false;
                }
            }
            }
        } else if ((((bArr[i9] == 99) && (bArr[(i9 + 1)] == 110)) && (bArr[(i9 + 2)] == 118))) {
            {
            if (((i2 & 8) != 0)) {
                {
                continue;
                }
            } else if ((i != 0)) {
                {
                (self->data[0] = NULL);
                (self->data[0] = J2C_NEWARR(int8_t, i7));
                J2C_arraycopy(bArr, i8, self->data[0], 0, i7, sizeof(*(self->data[0])));
                }
            } else if ((!j2c_virt_binCnv_3((void *)(self), bArr, i8, i7))) {
                {
                GameData_Dispose(self, globalWork);
                return false;
                }
            }
            }
        } else if ((((bArr[i9] == 100) && (bArr[(i9 + 1)] == 97)) && (bArr[(i9 + 2)] == 99))) {
            {
            if (((i2 & 16) != 0)) {
                {
                continue;
                }
            } else if ((i != 3)) {
                {
                (self->data[3] = NULL);
                (self->data[3] = J2C_NEWARR(int8_t, i7));
                J2C_arraycopy(bArr, i8, self->data[3], 0, i7, sizeof(*(self->data[3])));
                }
            } else if ((!j2c_virt_binCnv_3((void *)(self), bArr, i8, i7))) {
                {
                GameData_Dispose(self, globalWork);
                return false;
                }
            }
            }
        } else if ((((bArr[i9] == 115) && (bArr[(i9 + 1)] == 112)) && (bArr[(i9 + 2)] == 114))) {
            {
            if ((((i2 & 32) == 0) && ((bArr2 = J2C_NEWARR(int8_t, i7)) != NULL))) {
                {
                J2C_arraycopy(bArr, i8, bArr2, 0, i7, sizeof(*(bArr2)));
                if ((self->sprite != NULL)) {
                    {
                    SpriteData_Dispose(self->sprite, globalWork);
                    (self->sprite = NULL);
                    }
                }
                (self->sprite = SpriteData_new());
                (self->sprite->id = self->id);
                SpriteData_Init__1(self->sprite, globalWork, bArr2);
                if ((!self->sprite->keepsSource)) {
                    Utility_freeArray(bArr2);
                }
                }
            }
            }
        } else if (((((bArr[i9] == 119) && (bArr[(i9 + 1)] == 97)) && (bArr[(i9 + 2)] == 118)) && ((i2 & 64) == 0))) {
            {
            (self->sound[self->iSoundCount] = NULL);
            (self->sound[self->iSoundCount] = J2C_NEWARR(int8_t, i7));
            if ((self->sound[self->iSoundCount] != NULL)) {
                {
                J2C_arraycopy(bArr, i8, self->sound[self->iSoundCount], 0, i7, sizeof(*(self->sound[self->iSoundCount])));
                (self->iSoundCount++);
                }
            }
            }
        }
        }
    }
    return true;
}

/* completo: 0 TODO */
bool GameData_Init__1(GameData *self, GlobalWork * globalWork, const char * str, int32_t i, int32_t i2) {
    return GameData_Init2(self, globalWork, str, i, i2);
}

/* completo: 0 TODO */
bool GameData_decodeData(GameData *self, GlobalWork * globalWork, int8_t * bArr, int32_t i, int32_t i2, int32_t i3, int32_t i4, int32_t i5) {
    switch (i3) {
    case 1633907712:
        if (((i5 & 2) != 0)) {
            {
            return true;
            }
        }
        if ((i4 != 1)) {
            {
            (self->data[1] = NULL);
            (self->data[1] = J2C_NEWARR(int8_t, i2));
            J2C_arraycopy(bArr, i, self->data[1], 0, i2, sizeof(*(self->data[1])));
            return true;
            }
        }
        if (GameData_binCnv__1(self, 1, bArr, i, i2)) {
            {
            return true;
            }
        }
        GameData_Dispose(self, globalWork);
        return false;
    case 1651076608:
        if (((i5 & 4) != 0)) {
            {
            return true;
            }
        }
        if ((i4 != 2)) {
            {
            (self->data[2] = NULL);
            (self->data[2] = J2C_NEWARR(int8_t, i2));
            J2C_arraycopy(bArr, i, self->data[2], 0, i2, sizeof(*(self->data[2])));
            return true;
            }
        }
        if (GameData_binCnv__1(self, 2, bArr, i, i2)) {
            {
            return true;
            }
        }
        GameData_Dispose(self, globalWork);
        return false;
    case 1668183552:
        if (((i5 & 8) != 0)) {
            {
            return true;
            }
        }
        if ((i4 != 0)) {
            {
            (self->data[0] = NULL);
            (self->data[0] = J2C_NEWARR(int8_t, i2));
            J2C_arraycopy(bArr, i, self->data[0], 0, i2, sizeof(*(self->data[0])));
            return true;
            }
        }
        if (GameData_binCnv__1(self, 3, bArr, i, i2)) {
            {
            return true;
            }
        }
        GameData_Dispose(self, globalWork);
        return false;
    case 1684103936:
        if (((i5 & 16) != 0)) {
            {
            return true;
            }
        }
        if ((i4 != 3)) {
            {
            (self->data[3] = NULL);
            (self->data[3] = J2C_NEWARR(int8_t, i2));
            J2C_arraycopy(bArr, i, self->data[3], 0, i2, sizeof(*(self->data[3])));
            return true;
            }
        }
        if (GameData_binCnv__1(self, 4, bArr, i, i2)) {
            {
            return true;
            }
        }
        GameData_Dispose(self, globalWork);
        return false;
    case 1886283520:
        if (((i5 & 1) != 0)) {
            {
            return true;
            }
        }
        AndroidGLTexture * androidGLTexture = AndroidGLTexture_new__1();
        AndroidGLTexture_loadTexture__3(androidGLTexture, globalWork->gl, bArr, i, i2, true, self->id);
        J2CList_add(self->imageList, (void *)(androidGLTexture));
        return true;
    case 1936749056:
        if (((i5 & 32) != 0)) {
            {
            return true;
            }
        }
        if ((self->sprite != NULL)) {
            {
            SpriteData_Dispose(self->sprite, globalWork);
            (self->sprite = NULL);
            }
        }
        if ((i2 <= 0)) {
            {
            return true;
            }
        }
        (self->sprite = SpriteData_new());
        (self->sprite->id = self->id);
        j2c_virt_Init_3_GlobalWork_int_byteArr((void *)(self->sprite), globalWork, i, bArr);
        return true;
    case 2002875904:
        (self->sound[self->iSoundCount] = NULL);
        (self->sound[self->iSoundCount] = J2C_NEWARR(int8_t, i2));
        if ((self->sound[self->iSoundCount] == NULL)) {
            {
            return true;
            }
        }
        int8_t * * bArr2 = self->sound;
        int32_t i6 = self->iSoundCount;
        (self->iSoundCount = (i6 + 1));
        J2C_arraycopy(bArr, i, bArr2[i6], 0, i2, sizeof(*(bArr2[i6])));
        return true;
    default:
        if (FormatDetector_isTexture__2(bArr, i, i2)) {
            j2c_virt_decodeData_7((void *)(self), globalWork, bArr, i, i2, 1886283520, i4, i5);
        }
        return true;
    }
}

/* completo: 0 TODO */
int8_t * GameData_getData(GameData *self, int32_t i) {
    return self->data[i];
}

/* completo: 0 TODO */
int32_t GameData_getImage(GameData *self, int32_t i) {
    if (((self->imglistsize > 0) && (self->newimglistsize > 0))) {
        (i = (self->imglistsize + i));
    }
    AndroidGLTexture * androidGLTexture;
    if ((((i < 0) || (i >= J2CList_size(self->imageList))) || ((androidGLTexture = ((AndroidGLTexture *)(J2CList_get(self->imageList, i)))) == NULL))) {
        {
        return 0;
        }
    }
    return AndroidGLTexture_GetImage(androidGLTexture);
}

/* completo: 0 TODO */
int32_t GameData_getImageHeight(GameData *self, int32_t i) {
    if (((self->imglistsize > 0) && (self->newimglistsize > 0))) {
        (i = (self->imglistsize + i));
    }
    AndroidGLTexture * androidGLTexture;
    if ((((i < 0) || (i >= J2CList_size(self->imageList))) || ((androidGLTexture = ((AndroidGLTexture *)(J2CList_get(self->imageList, i)))) == NULL))) {
        {
        return 1;
        }
    }
    return AndroidGLTexture_GetHeight(androidGLTexture);
}

/* completo: 0 TODO */
int32_t GameData_getImageWidth(GameData *self, int32_t i) {
    if (((self->imglistsize > 0) && (self->newimglistsize > 0))) {
        (i = (self->imglistsize + i));
    }
    AndroidGLTexture * androidGLTexture;
    if ((((i < 0) || (i >= J2CList_size(self->imageList))) || ((androidGLTexture = ((AndroidGLTexture *)(J2CList_get(self->imageList, i)))) == NULL))) {
        {
        return 1;
        }
    }
    return AndroidGLTexture_GetWidth(androidGLTexture);
}

/* completo: 0 TODO */
int32_t GameData_getSoundCount(GameData *self) {
    return self->iSoundCount;
}

/* completo: 0 TODO */
int8_t * GameData_getSoundData(GameData *self, int32_t i) {
    return self->sound[i];
}

/* completo: 0 TODO */
SpriteData * GameData_getSprite(GameData *self) {
    return self->sprite;
}

/* completo: 0 TODO */
bool GameData_InitSlot(GameData *self, GlobalWork * globalWork, const char * str, int32_t i, int32_t i2) {
    return GameData_Init2(self, globalWork, str, i, i2);
}

bool GameData_Init2(GameData *self, GlobalWork * globalWork, const char * str, int32_t i, int32_t i2) {
    if ((self->SUB != NULL)) {
        return GameData_InitSub(self, globalWork, str, self->SUB, i, i2);
    }
    (self->NAME = J2C_strkeep(str));
    GameData_Dispose(self, globalWork);
    if (((str == NULL) || (Str_len(str) <= 0))) {
        {
        return false;
        }
    }
    File * file = AndroidData_getFile(Utility_activ, "");
    if ((!File_exists(file))) {
        {
        File_mkdirs(file);
        }
    }
    /* Caminho em fluxo (RAM baixa): .pac simples, sem o compilador de dump. */
    if (!(Utility_Dump() && (!AndroidData_privatem))) {
        FILE * fp = GameData_openPacStream(str);
        if (fp) {
            int rc = GameData_initStream(self, globalWork, fp, i, i2);
            fclose(fp);
            if (rc >= 0) return rc == 1;
        }
    }
    /* Caminho antigo: le o arquivo inteiro (zip, criptografado, dump). */
    int8_t * bytes = GameData_readPacBytes(self, str);
    if ((Utility_Dump() && (!AndroidData_privatem))) {
        {
        Compiler * compilerInstance = Compiler_new();
        return Compiler_startCompile__1(compilerInstance, globalWork, GlobalWork_getTCBM(globalWork), self->id, i, bytes);
        }
    }
    if (GameData_isZip(bytes)) {
        return GameData_InitFromZip__0(self, globalWork, bytes, i, str);
    } else {
        /* Java deixava o byte[] do .pac para o GC (~7 MB no boot); aqui libera apos decodificar. */
        bool ok = GameData_Init__0(self, globalWork, bytes, i, i2);
        J2C_arrfree(bytes);
        return ok;
    }
}

/* completo: 0 TODO */
bool GameData_InitSub(GameData *self, GlobalWork * globalWork, const char * str, const char * sub, int32_t i, int32_t i2) {
    (self->NAME = J2C_strkeep(str));
    (self->SUB = J2C_strkeep(sub));
    GameData_Dispose(self, globalWork);
    if ((((str == NULL) || (Str_len(str) <= 0)) || (sub == NULL))) {
        {
        return false;
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int8_t * bytes = GameData_readPacBytes(self, str);
            if ((Utility_Dump() && (!AndroidData_privatem))) {
                {
                bool j2c_return_2 = Compiler_startCompileSub(Compiler_new(), globalWork, GlobalWork_getTCBM(globalWork), self, self->id, sub, i, bytes);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
                }
            }
            if ((!GameData_isZip(bytes))) {
                {
                LogUtil_log(J2C_concat(J2C_concat(J2C_concat(J2C_concat("InitSub: ", str), ".pac não é zip, não tem pastas nem zips internos ("), sub), ")"));
                bool j2c_return_3 = false;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
                }
            }
            int8_t * nested = GameData_findNestedZip(bytes, sub);
            if ((nested != NULL)) {
                bool j2c_return_4 = GameData_InitFromZip__1(self, globalWork, nested, i, str, NULL);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_4;
            }
            bool j2c_return_5 = GameData_InitFromZip__1(self, globalWork, bytes, i, str, sub);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_5;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * e = j2c_te1;
                (void)e;
                LogUtil_log(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("InitSub ", str), "/"), sub), ": "), J2C_ex_toString(e)));
                return false;
            }
        }
    }
}

/* completo: 0 TODO */
int8_t * GameData_findNestedZip(int8_t * outer, const char * sub) {
    const char * want = J2C_concat(sub, ".zip");
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = {  };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 0);
        if (setjmp(j2c_tf1.jb) == 0) {
            ZipInputStream * zis = ZipInputStream_new(ByteArrayInputStream_new(outer));
            ZipEntry * volatile e;
            while (((e = ZipInputStream_getNextEntry(zis)) != NULL)) {
                {
                if (ZipEntry_isDirectory(e)) {
                    continue;
                }
                const char * n = Str_toLower(Str_replace(ZipEntry_getName(e), '\\', '/'));
                if (Str_eq(n, want)) {
                    int8_t * j2c_return_2 = BuildBinary_readAllBytes(zis);
                    ZipInputStream_close(zis);
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_2;
                }
                }
            }
            ZipInputStream_close(zis);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
        }
    }
    return NULL;
}

int8_t * GameData_readPacBytes(GameData *self, const char * str) {
    int8_t * bytes = NULL;
    File * pacFile = AndroidData_getFile(Utility_activ, J2C_concat(str, ".pac"));
    int8_t * marker = Str_getBytes("gdgohan");
    if ((AndroidData_assets && (!File_exists(pacFile)))) {
        (bytes = Utility_getBytes(AssetManager_openIS(Context_getAssets(Utility_activ), J2C_concat(str, ".pac"))));
    } else {
        (bytes = Utility_getBytes(FileInputStream_new(pacFile)));
    }
    if (((bytes != NULL) && GameData_startsWith(bytes, marker))) {
        {
        if ((GameData_key1 == NULL)) {
            (GameData_key1 = GameData_hexStringToByteArray("EFC12001DCF7BB72FACBF201"));
        }
        if ((GameData_key2 == NULL)) {
            (GameData_key2 = GameData_hexStringToByteArray("7A7565206D6F64736D6F6473"));
        }
        for (int32_t i3 = 0; (i3 < J2C_ALEN(bytes)); (i3++)) {
            {
            if ((bytes[i3] == 1)) {
                {
                (bytes[i3] = 5);
                }
            } else if ((bytes[i3] == 5)) {
                {
                (bytes[i3] = 1);
                }
            }
            }
        }
        int32_t length = J2C_ALEN(marker);
        int32_t length2 = (J2C_ALEN(bytes) - length);
        int8_t * bArr = J2C_NEWARR(int8_t, length2);
        J2C_arraycopy(bytes, length, bArr, 0, length2, sizeof(*(bArr)));
        GameData_xorInPlace(bArr, GameData_key1);
        GameData_xorInPlace(bArr, GameData_key2);
        J2C_arrfree(bytes);
        (bytes = bArr);
        }
    }
    return bytes;
}

/* completo: 0 TODO */
bool GameData_isZip(int8_t * data) {
    return ((((((data != NULL) && (J2C_ALEN(data) > 4)) && (data[0] == 0x50)) && (data[1] == 0x4B)) && (data[2] == 0x03)) && (data[3] == 0x04));
}

/* completo: 0 TODO */
bool GameData_isZipFast(File * file) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            FileInputStream * fis = FileInputStream_new(file);
            int8_t * header = J2C_NEWARR(int8_t, 4);
            if ((InputStream_readArray(((InputStream *)(fis)), header) != 4)) {
                bool j2c_return_2 = false;
                FileInputStream_close(fis);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            bool j2c_return_3 = ((((header[0] == 0x50) && (header[1] == 0x4B)) && (header[2] == 0x03)) && (header[3] == 0x04));
            FileInputStream_close(fis);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            FileInputStream_close(fis);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                return false;
            }
        }
    }
}

/* completo: 0 TODO */
int8_t * GameData_hexStringToByteArray(const char * str) {
    int32_t length = Str_len(str);
    int8_t * bArr = J2C_NEWARR(int8_t, (length / 2));
    for (int32_t i = 0; (i < length); (i += 2)) {
        {
        (bArr[(i / 2)] = ((int8_t)(((J2C_charDigit(Str_charAt(str, i), 16) << 4) + J2C_charDigit(Str_charAt(str, (i + 1)), 16)))));
        }
    }
    return bArr;
}

/* completo: 0 TODO */
int8_t * GameData_xorDecrypt(GameData *self, int8_t * bArr, int8_t * bArr2) {
    int8_t * bArr3 = J2C_NEWARR(int8_t, J2C_ALEN(bArr));
    for (int32_t i = 0; (i < J2C_ALEN(bArr)); (i++)) {
        {
        (bArr3[i] = ((int8_t)((bArr[i] ^ bArr2[(i % J2C_ALEN(bArr2))]))));
        }
    }
    return bArr3;
}

/* completo: 0 TODO */
void GameData_xorInPlace(int8_t * data, int8_t * key) {
    for (int32_t i = 0; (i < J2C_ALEN(data)); (i++)) {
        {
        (data[i] ^= key[(i % J2C_ALEN(key))]);
        }
    }
}

/* completo: 0 TODO */
bool GameData_startsWith(int8_t * data, int8_t * prefix) {
    if ((J2C_ALEN(data) < J2C_ALEN(prefix))) {
        return false;
    }
    for (int32_t i = 0; (i < J2C_ALEN(prefix)); (i++)) {
        {
        if ((data[i] != prefix[i])) {
            return false;
        }
        }
    }
    return true;
}

/* completo: 0 TODO */
bool GameData_InitFromFolder(GameData *self, GlobalWork * globalWork, File * folder, int32_t i) {
    GameData_Dispose(self, globalWork);
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            File * * files = File_listFiles(folder);
            if ((files == NULL)) {
                bool j2c_return_2 = false;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            J2C_sortPtrs((void **)(files), (int32_t)J2C_ALEN(files), (J2CCmpFn)GameData_anon1_compare, (void *)GameData_anon1_new(self), J2C_K_STR);
            const char * folderName = File_getName(folder);
            for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
                File * f = files[j2c_iNone];
                {
                int8_t * volatile data = NULL;
                const char * name = Str_toLower(File_getName(f));
                if (((File_isFile(f) && Str_endsWith(name, ".zip")) && CharT_isSubFolder(Str_sub2(name, 0, (Str_len(name) - 4))))) {
                    continue;
                }
                if (File_isFile(f)) {
                    {
                    {
                        J2CExFrame j2c_tf3;
                        static const int32_t j2c_tc3[] = { J2C_EX_Exception };
                        J2C_ex_push(&j2c_tf3, j2c_tc3, 1);
                        if (setjmp(j2c_tf3.jb) == 0) {
                            (data = Utility_getBytes(FileInputStream_new(f)));
                            J2C_ex_pop(&j2c_tf3);
                        } else {
                            void *j2c_te3 = j2c_tf3.exc;
                            if (J2C_ex_is(j2c_te3, J2C_EX_Exception)) {
                                void * e = j2c_te3;
                                (void)e;
                                continue;
                            }
                        }
                    }
                    if (Str_endsWith(name, ".cnv")) {
                        {
                        if ((Str_contains(folderName, "gamedata") || Str_contains(folderName, "text00"))) {
                            {
                            if ((i != GameData_TYPE_CNV)) {
                                (self->data[GameData_TYPE_CNV] = data);
                            }
                            continue;
                            }
                        }
                        if ((i != GameData_TYPE_CNV)) {
                            (self->data[GameData_TYPE_CNV] = data);
                        } else {
                            j2c_virt_binCnv_3((void *)(self), data, 0, J2C_ALEN(data));
                        }
                        }
                    } else if (Str_endsWith(name, ".act")) {
                        {
                        if ((i != GameData_TYPE_ACT)) {
                            (self->data[GameData_TYPE_ACT] = data);
                        } else {
                            j2c_virt_binCnv_3((void *)(self), data, 0, J2C_ALEN(data));
                        }
                        }
                    } else if (Str_endsWith(name, ".bin")) {
                        {
                        if ((i != GameData_TYPE_BIN)) {
                            (self->data[GameData_TYPE_BIN] = data);
                        } else {
                            j2c_virt_binCnv_3((void *)(self), data, 0, J2C_ALEN(data));
                        }
                        }
                    } else if (Str_endsWith(name, ".dac")) {
                        {
                        if ((i != GameData_TYPE_DAC)) {
                            (self->data[GameData_TYPE_DAC] = data);
                        } else {
                            j2c_virt_binCnv_3((void *)(self), data, 0, J2C_ALEN(data));
                        }
                        }
                    } else if (FormatDetector_isTexture__1(data)) {
                        {
                        AndroidGLTexture * tex = AndroidGLTexture_new__1();
                        AndroidGLTexture_loadTexture__3(tex, globalWork->gl, data, 0, J2C_ALEN(data), true, self->id);
                        J2CList_add(self->imageList, (void *)(tex));
                        }
                    } else if (Str_endsWith(name, ".spr")) {
                        {
                        (self->sprite = SpriteData_new());
                        (self->sprite->id = self->id);
                        SpriteData_Init__1(self->sprite, globalWork, data);
                        }
                    } else if (Str_endsWith(name, ".wav")) {
                        {
                        (self->sound[(self->iSoundCount++)] = data);
                        }
                    } else if (GameData_isDumpTextFile(name)) {
                        {
                        }
                    } else if ((Str_eq(GameData_detectOBJorMTL(data), "OBJ") && (GameData_obj != NULL))) {
                        {
                        bool volatile exists = false;
                        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(GameData_obj); j2c_iNone++) {
                            int8_t * item = (int8_t *)J2CList_get(GameData_obj, j2c_iNone);
                            {
                            if (J2C_arrEquals(item, data, sizeof(*(item)))) {
                                {
                                (exists = true);
                                break;
                                }
                            }
                            }
                        }
                        if ((!exists)) {
                            {
                            J2CList_add(GameData_obj, (void *)(data));
                            }
                        }
                        }
                    } else if ((Str_eq(GameData_detectOBJorMTL(data), "MTL") && (GameData_mtl != NULL))) {
                        {
                        bool volatile exists = false;
                        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(GameData_mtl); j2c_iNone++) {
                            int8_t * item = (int8_t *)J2CList_get(GameData_mtl, j2c_iNone);
                            {
                            if (J2C_arrEquals(item, data, sizeof(*(item)))) {
                                {
                                (exists = true);
                                break;
                                }
                            }
                            }
                        }
                        if ((!exists)) {
                            {
                            J2CList_add(GameData_mtl, (void *)(data));
                            if ((J2CList_size(GameData_obj) != J2CList_size(GameData_mtl))) {
                                continue;
                            }
                            for (int32_t v = 0; (v < J2CList_size(GameData_obj)); (v++)) {
                                {
                                if (((((int8_t *)(J2CList_get(GameData_obj, v))) != NULL) && (((int8_t *)(J2CList_get(GameData_mtl, v))) != NULL))) {
                                    {
                                    AndroidGLModelWithTransform * model = Utility_createModel__1(((int8_t *)(J2CList_get(GameData_obj, v))), ((int8_t *)(J2CList_get(GameData_mtl, v))), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
                                    J2CList_add(self->models, (void *)(model));
                                    }
                                }
                                }
                            }
                            (GameData_temp = self);
                            }
                        }
                        }
                    }
                    }
                } else if (Str_endsWith(name, ".spr")) {
                    {
                    {
                        J2CExFrame j2c_tf4;
                        static const int32_t j2c_tc4[] = { J2C_EX_Exception };
                        J2C_ex_push(&j2c_tf4, j2c_tc4, 1);
                        if (setjmp(j2c_tf4.jb) == 0) {
                            (self->sprite = SpriteData_new());
                            (self->sprite->id = self->id);
                            SpriteData_Init__3(self->sprite, globalWork, f);
                            J2C_ex_pop(&j2c_tf4);
                        } else {
                            void *j2c_te4 = j2c_tf4.exc;
                            if (J2C_ex_is(j2c_te4, J2C_EX_Exception)) {
                                void * e = j2c_te4;
                                (void)e;
                                Utility_showToast__1(Str_valueOfObj((const void *)(J2C_ex_getMessage(e))));
                            }
                        }
                    }
                    }
                }
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * e = j2c_te1;
                (void)e;
                LogUtil_log(J2C_concat(J2C_concat(J2C_concat("InitFromFolder ", ((const char *)(folder))), ": "), J2C_ex_toString(e)));
                J2C_ex_printStackTrace(e);
                return false;
            }
        }
    }
    return true;
}

/* completo: 0 TODO */
bool GameData_isDumpTextFile(const char * lowerName) {
    return (((((Str_endsWith(lowerName, ".txt") || Str_endsWith(lowerName, ".gdt")) || Str_endsWith(lowerName, ".db")) || Str_endsWith(lowerName, ".json")) || Str_endsWith(lowerName, ".dumpfmt")) || Str_startsWith(lowerName, "."));
}

/* completo: 0 TODO */
bool GameData_InitFromZip__0(GameData *self, GlobalWork * globalWork, int8_t * zip, int32_t i, const char * str) {
    return GameData_InitFromZip__1(self, globalWork, zip, i, str, NULL);
}

/* completo: 0 TODO */
bool GameData_InitFromZip__1(GameData *self, GlobalWork * globalWork, int8_t * zip, int32_t i, const char * str, const char * sub) {
    GameData_Dispose(self, globalWork);
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            ZipInputStream * zis = ZipInputStream_new(ByteArrayInputStream_new(zip));
            J2CList * entries = J2CList_new();
            J2CMap * entryData = J2CMap_new();
            ZipEntry * volatile entry;
            while (((entry = ZipInputStream_getNextEntry(zis)) != NULL)) {
                {
                if (ZipEntry_isDirectory(entry)) {
                    continue;
                }
                int8_t * data = BuildBinary_readAllBytes(zis);
                J2CList_add(entries, (void *)(entry));
                J2CMap_putK(entryData, ((const void *)((void *)(J2C_strkeep(ZipEntry_getName(entry))))), (void *)((void *)(data)), J2C_K_STR);
                }
            }
            J2CList_sortCmp(entries, (J2CCmpFn)GameData_anon2_compare, (void *)GameData_anon2_new(self), J2C_K_PTR);
            for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(entries); j2c_iNone++) {
                ZipEntry * e = (ZipEntry *)J2CList_get(entries, j2c_iNone);
                {
                const char * volatile name = Str_toLower(Str_replace(ZipEntry_getName(e), '\\', '/'));
                int32_t slash = Str_indexOfC(name, '/');
                const char * first = ((slash > 0) ? Str_sub2(name, 0, slash) : NULL);
                if ((sub == NULL)) {
                    {
                    if (((first != NULL) && CharT_isSubFolder(first))) {
                        continue;
                    }
                    if ((((first == NULL) && Str_endsWith(name, ".zip")) && CharT_isSubFolder(Str_sub2(name, 0, (Str_len(name) - 4))))) {
                        continue;
                    }
                    }
                } else {
                    {
                    if (((first == NULL) || (!Str_eq(first, sub)))) {
                        continue;
                    }
                    (name = Str_sub(name, (slash + 1)));
                    }
                }
                int8_t * data = ((int8_t *)(J2CMap_get(entryData, ((const void *)(ZipEntry_getName(e))))));
                ByteArrayInputStream * ba = ByteArrayInputStream_new(data);
                if (Str_endsWith(name, ".dac.txt")) {
                    {
                    int8_t * data2 = (Str_eq(Str_toLower(str), "gamedata") ? BinBuilder_build__2(PacBuilder_readFastText(ba)) : (Str_eq(Str_toLower(str), "text00") ? Text00Builder_build__1(PacBuilder_readFastText(ba)) : PacBuilder_buildDacBinary__0(data)));
                    if ((i != GameData_TYPE_DAC)) {
                        (self->data[GameData_TYPE_DAC] = data2);
                    } else {
                        {
                        j2c_virt_binCnv_3((void *)(self), data2, 0, J2C_ALEN(data2));
                        }
                    }
                    }
                } else if (Str_endsWith(name, ".cnv.txt")) {
                    {
                    int8_t * data2 = CnvBuilder_build__2(str, PacBuilder_readFastText(ba));
                    if ((i != GameData_TYPE_CNV)) {
                        (self->data[GameData_TYPE_CNV] = data);
                    } else {
                        {
                        j2c_virt_binCnv_3((void *)(self), data2, 0, J2C_ALEN(data2));
                        }
                    }
                    }
                } else if (Str_endsWith(name, ".bin.txt")) {
                    {
                    int8_t * data2 = BinBuilder_build__2(PacBuilder_readFastText(ba));
                    if ((i != GameData_TYPE_CNV)) {
                        (self->data[GameData_TYPE_CNV] = data);
                    } else {
                        {
                        j2c_virt_binCnv_3((void *)(self), data2, 0, J2C_ALEN(data2));
                        }
                    }
                    }
                } else if (Str_endsWith(name, ".cnv")) {
                    {
                    if ((i != GameData_TYPE_CNV)) {
                        (self->data[GameData_TYPE_CNV] = data);
                    } else {
                        j2c_virt_binCnv_3((void *)(self), data, 0, J2C_ALEN(data));
                    }
                    }
                } else if (Str_endsWith(name, ".act")) {
                    {
                    if ((i != GameData_TYPE_ACT)) {
                        (self->data[GameData_TYPE_ACT] = data);
                    } else {
                        j2c_virt_binCnv_3((void *)(self), data, 0, J2C_ALEN(data));
                    }
                    }
                } else if (Str_endsWith(name, ".bin")) {
                    {
                    if ((i != GameData_TYPE_BIN)) {
                        (self->data[GameData_TYPE_BIN] = data);
                    } else {
                        j2c_virt_binCnv_3((void *)(self), data, 0, J2C_ALEN(data));
                    }
                    }
                } else if (Str_endsWith(name, ".dac")) {
                    {
                    if ((i != GameData_TYPE_DAC)) {
                        (self->data[GameData_TYPE_DAC] = data);
                    } else {
                        j2c_virt_binCnv_3((void *)(self), data, 0, J2C_ALEN(data));
                    }
                    }
                } else if (FormatDetector_isTexture__1(data)) {
                    {
                    AndroidGLTexture * tex = AndroidGLTexture_new__1();
                    AndroidGLTexture_loadTexture__3(tex, globalWork->gl, data, 0, J2C_ALEN(data), true, self->id);
                    J2CList_add(self->imageList, (void *)(tex));
                    }
                } else if (Str_endsWith(name, ".spr")) {
                    {
                    (self->sprite = SpriteData_new());
                    (self->sprite->id = self->id);
                    SpriteData_InitZip(self->sprite, globalWork, ByteArrayInputStream_new(data));
                    }
                } else if (Str_endsWith(name, ".wav")) {
                    {
                    (self->sound[(self->iSoundCount++)] = data);
                    }
                } else {
                    {
                    const char * type = GameData_detectOBJorMTL(data);
                    if ((Str_eq("OBJ", type) && (GameData_obj != NULL))) {
                        {
                        if ((!GameData_contains(self, GameData_obj, data))) {
                            J2CList_add(GameData_obj, (void *)(data));
                        }
                        }
                    } else if ((Str_eq("MTL", type) && (GameData_mtl != NULL))) {
                        {
                        if ((!GameData_contains(self, GameData_mtl, data))) {
                            {
                            J2CList_add(GameData_mtl, (void *)(data));
                            if ((J2CList_size(GameData_obj) != J2CList_size(GameData_mtl))) {
                                continue;
                            }
                            for (int32_t v = 0; (v < J2CList_size(GameData_obj)); (v++)) {
                                {
                                if (((((int8_t *)(J2CList_get(GameData_obj, v))) != NULL) && (((int8_t *)(J2CList_get(GameData_mtl, v))) != NULL))) {
                                    {
                                    AndroidGLModelWithTransform * model = Utility_createModel__1(((int8_t *)(J2CList_get(GameData_obj, v))), ((int8_t *)(J2CList_get(GameData_mtl, v))), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
                                    J2CList_add(self->models, (void *)(model));
                                    }
                                }
                                }
                            }
                            (GameData_temp = self);
                            }
                        }
                        }
                    }
                    }
                }
                }
            }
            ZipInputStream_close(zis);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return false;
            }
        }
    }
    return true;
}

/* completo: 0 TODO */
bool GameData_contains(GameData *self, J2CList * list, int8_t * data) {
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(list); j2c_iNone++) {
        int8_t * b = (int8_t *)J2CList_get(list, j2c_iNone);
        {
        if (J2C_arrEquals(b, data, sizeof(*(b)))) {
            return true;
        }
        }
    }
    return false;
}

/* completo: 0 TODO */
int8_t * GameData_fileToBytes(File * file) {
    FileInputStream * fis = FileInputStream_new(file);
    int8_t * bytes = J2C_NEWARR(int8_t, ((int32_t)(File_length(file))));
    DataInputStream * dis = DataInputStream_new(fis);
    DataInputStream_readFullyAll(dis, bytes);
    DataInputStream_close(dis);
    FileInputStream_close(fis);
    return bytes;
}

/* completo: 0 TODO */
const char * GameData_detectOBJorMTL(int8_t * data) {
    const char * content = Str_toLower(Str_fromBytes(data));
    if (Str_contains(content, "newmtl")) {
        return "MTL";
    }
    if ((((Str_contains(content, "v ") || Str_contains(content, "f ")) || Str_contains(content, "vt ")) || Str_contains(content, "vn "))) {
        return "OBJ";
    }
    return "UNKNOWN";
}

void GameData__clinit(void) {
    GameData_SOUND_MAX = 30;
    GameData_TYPE_ACT = 1;
    GameData_TYPE_BIN = 2;
    GameData_TYPE_CNV = 0;
    GameData_TYPE_DAC = 3;
    GameData_TYPE_MAX = 4;
    GameData_obj = J2CList_new();
    GameData_mtl = J2CList_new();
    GameData_obj2 = J2CList_new();
    GameData_mtl2 = J2CList_new();
    GameData_key1 = NULL;
    GameData_key2 = NULL;
}

