/* j2c v4: PrivGameData */
#include "j2c_all.h"

ByteBuffer * PrivGameData_temporalFile;
int32_t PrivGameData_temporalFile_size;
int32_t PrivGameData_m;
int32_t PrivGameData_j;
int32_t PrivGameData_k;
int32_t PrivGameData_l;
int32_t PrivGameData_p;
int32_t PrivGameData_iext;
int32_t PrivGameData_q;
int32_t PrivGameData_r;
int32_t PrivGameData_n;
int32_t PrivGameData_o;
int32_t PrivGameData_f;
int32_t PrivGameData_c;
int32_t PrivGameData_b;
int32_t PrivGameData_d;
int32_t PrivGameData_e;
int32_t PrivGameData_g;
int32_t PrivGameData_h;
bool PrivGameData_isPriv;
void PrivGameData___init(PrivGameData *self) {
    if (!self) return;
}

PrivGameData *PrivGameData_new(void) {
    PrivGameData *self = (PrivGameData *)J2C_OBJECT_CALLOC(1, sizeof(PrivGameData));
    if (!self) return NULL;
    self->__cls = PrivGameData_CLSID;
    PrivGameData___init(self);
    return self;
}

/* completo: 0 TODO */
bool PrivGameData_Init__0(PrivGameData *self, GlobalWork * var1, ByteBuffer * var2, int32_t var3, int32_t var4) {
    GameData_Dispose(self, var1);
    bool var22;
    if ((var2 == NULL)) {
        {
        (var22 = false);
        }
    } else {
        {
        ByteBuffer_positionSet(var2, 0);
        int32_t var6 = (((ByteBuffer_get(var2) & 255) | ((ByteBuffer_get(var2) & 255) << 8)) ^ PrivGameData_m);
        int32_t var5 = 0;
        while (true) {
            {
            if ((var5 >= var6)) {
                {
                (var22 = true);
                break;
                }
            }
            ByteBuffer_positionSet(var2, ((var5 << 4) + 2));
            int8_t var20 = ByteBuffer_get(var2);
            int8_t var17 = ByteBuffer_get(var2);
            int8_t var21 = ByteBuffer_get(var2);
            int8_t var11 = ByteBuffer_get(var2);
            int32_t var7 = PrivGameData_j;
            int8_t var13 = ByteBuffer_get(var2);
            int8_t var19 = ByteBuffer_get(var2);
            int8_t var15 = ByteBuffer_get(var2);
            int8_t var8 = ByteBuffer_get(var2);
            int32_t var10 = PrivGameData_k;
            int8_t var9 = ByteBuffer_get(var2);
            int8_t var16 = ByteBuffer_get(var2);
            int8_t var18 = ByteBuffer_get(var2);
            int8_t var12 = ByteBuffer_get(var2);
            int32_t var14 = PrivGameData_l;
            ByteBuffer_positionSet(var2, ((((((((var20 & 255) | ((var17 & 255) << 8)) | ((var21 & 255) << 16)) | ((var11 & 255) << 24)) ^ var5) ^ var7) + (var6 << 4)) + 2));
            if ((!PrivGameData_decodeData(self, var1, var5, var2, ((((((var13 & 255) | ((var19 & 255) << 8)) | ((var15 & 255) << 16)) | ((var8 & 255) << 24)) ^ var5) ^ var10), (((((((var9 & 255) << 24) | ((var16 & 255) << 16)) | ((var18 & 255) << 8)) | (var12 & 255)) ^ var5) ^ var14), var3, var4))) {
                {
                (var22 = false);
                break;
                }
            }
            (++var5);
            }
        }
        }
    }
    return var22;
}

/* completo: 0 TODO */
bool PrivGameData_Init__1(PrivGameData *self, GlobalWork * var1, const char * var2, int32_t var3, int32_t var4) {
    if ((!Str_isEmpty(TCBManajer_slotprefix))) {
        {
        bool z = GameData_InitSlot(self, var1, var2, var3, var4);
        if (z) {
            return z;
        } else {
            (var2 = Str_replace(Str_replace(var2, TCBManajer_slotpath, ""), TCBManajer_slotprefix, ""));
        }
        }
    }
    if (File_exists(AndroidData_getFile(Utility_activ, J2C_concat(var2, ".pac")))) {
        return GameData_Init2(self, var1, var2, var3, var4);
    }
    bool var6 = false;
    (self->NAME = J2C_strkeep(var2));
    GameData_Dispose(self, var1);
    bool volatile var5 = var6;
    if ((var2 != NULL)) {
        {
        (var5 = var6);
        if ((Str_len(var2) > 0)) {
            {
            {
            bool var10001;
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            ByteBuffer_positionSet(PrivGameData_temporalFile, 0);
            a * var7;
            J2CSB * var8;
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            (var7 = touhouflowerstap_privData);
            (var8 = J2CSB_new());
            (var5 = var6);
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            if ((!a_readFile(var7, j2c_virt_toString_0((void *)(J2C_TODO("String.append")))))) {
                {
                return var5;
                }
            }
            {
                J2CExFrame j2c_tf2;
                static const int32_t j2c_tc2[] = { J2C_EX_Exception };
                J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                if (setjmp(j2c_tf2.jb) == 0) {
                    (var5 = PrivGameData_Init__0(self, var1, PrivGameData_temporalFile, var3, var4));
                    bool j2c_return_3 = var5;
                    J2C_ex_pop(&j2c_tf2);
                    return j2c_return_3;
                    J2C_ex_pop(&j2c_tf2);
                } else {
                    void *j2c_te2 = j2c_tf2.exc;
                    if (J2C_ex_is(j2c_te2, J2C_EX_Exception)) {
                        void * var9 = j2c_te2;
                        (void)var9;
                        (var10001 = false);
                    }
                }
            }
            }
            J2C_BRK_1:;
            (var5 = var6);
            }
        }
        }
    }
    return var5;
}

/* completo: 0 TODO */
bool PrivGameData_binCnv(PrivGameData *self, int32_t var1, ByteBuffer * var2, int32_t var3) {
    bool var7 = true;
    (self->piGameData = NULL);
    (self->piGameDataPos = NULL);
    (self->piGameDataXSize = NULL);
    (self->piGameDataYSize = NULL);
    bool var6;
    {
    bool var10001;
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (self->piGameData = J2C_NEWARR(int16_t, var3));
    for ((var1 = 0); (var1 < var3); (++var1)) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (self->piGameData[var1] = ((int16_t)((ByteBuffer_get(var2) & 255))));
        }
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    int16_t var19 = self->piGameData[1];
    int16_t var17 = self->piGameData[0];
    (var3 = (PrivGameData_p ^ ((var19 << 8) | var17)));
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (self->piGameDataPos = J2C_NEWARR(int32_t, var3));
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (self->piGameDataXSize = J2C_NEWARR(int32_t, var3));
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (self->piGameDataYSize = J2C_NEWARR(int32_t, var3));
    (var1 = 0);
    while (true) {
        {
        (var6 = var7);
        if ((var1 >= var3)) {
            {
            return var6;
            }
        }
        int32_t var4 = ((var1 << 3) + 2);
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (self->piGameDataPos[var1] = ((((((self->piGameData[(var4 + 3)] << 24) | (self->piGameData[(var4 + 2)] << 16)) | (self->piGameData[(var4 + 1)] << 8)) | self->piGameData[var4]) ^ PrivGameData_iext) ^ var1));
        (var4 += 4);
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (self->piGameDataXSize[var1] = ((((self->piGameData[(var4 + 1)] << 8) | self->piGameData[var4]) ^ PrivGameData_q) ^ var1));
        int32_t var5 = (var4 + 2);
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        int32_t * var18 = self->piGameDataYSize;
        int16_t var20 = self->piGameData[(var5 + 1)];
        (var18[var1] = (((self->piGameData[var5] | (var20 << 8)) ^ PrivGameData_r) ^ var1));
        (++var1);
        }
    }
    }
    J2C_BRK_1:;
    (var6 = false);
    return var6;
}

/* completo: 0 TODO */
bool PrivGameData_decodeData(PrivGameData *self, GlobalWork * var1, int32_t var2, ByteBuffer * var3, int32_t var4, int32_t var5, int32_t var6, int32_t var7) {
    int32_t var8;
    bool var11;
    int8_t var14;
    int8_t var15;
    int8_t var16;
    if ((PrivGameData_f == var5)) {
        {
        if (((var7 & 1) == 0)) {
            {
            AndroidGLTexture * var12 = AndroidGLTexture_new__1();
            (var14 = ByteBuffer_get(var3));
            (var16 = ByteBuffer_get(var3));
            (var8 = PrivGameData_n);
            int8_t var9 = ByteBuffer_get(var3);
            (var15 = ByteBuffer_get(var3));
            int32_t var10 = PrivGameData_o;
            if ((!AndroidGLTexture_loadTexture__0(var12, ByteBuffer_position(var3), (var4 - 4), (((((var14 & 255) << 8) | (var16 & 255)) ^ var2) ^ var8), (((((var9 & 255) << 8) | (var15 & 255)) ^ var2) ^ var10), true))) {
                {
                (var11 = false);
                return var11;
                }
            }
            J2CList_add(self->imageList, (void *)(var12));
            }
        }
        }
    } else if ((PrivGameData_b == var5)) {
        {
        if (((var7 & 2) == 0)) {
            {
            if ((var6 != 1)) {
                {
                (self->data[1] = NULL);
                (self->data[1] = J2C_NEWARR(int8_t, var4));
                ByteBuffer_getBuf(var3, self->data[1], 0, var4);
                }
            } else if ((!PrivGameData_binCnv(self, 1, var3, var4))) {
                {
                GameData_Dispose(self, var1);
                (var11 = false);
                return var11;
                }
            }
            }
        }
        }
    } else if ((PrivGameData_c == var5)) {
        {
        if (((var7 & 4) == 0)) {
            {
            if ((var6 != 2)) {
                {
                (self->data[2] = NULL);
                (self->data[2] = J2C_NEWARR(int8_t, var4));
                ByteBuffer_getBuf(var3, self->data[2], 0, var4);
                }
            } else if ((!PrivGameData_binCnv(self, 2, var3, var4))) {
                {
                GameData_Dispose(self, var1);
                (var11 = false);
                return var11;
                }
            }
            }
        }
        }
    } else if ((PrivGameData_d == var5)) {
        {
        if (((var7 & 8) == 0)) {
            {
            if ((var6 != 0)) {
                {
                (self->data[0] = NULL);
                (self->data[0] = J2C_NEWARR(int8_t, var4));
                ByteBuffer_getBuf(var3, self->data[0], 0, var4);
                }
            } else if ((!PrivGameData_binCnv(self, 3, var3, var4))) {
                {
                GameData_Dispose(self, var1);
                (var11 = false);
                return var11;
                }
            }
            }
        }
        }
    } else if ((PrivGameData_e == var5)) {
        {
        if (((var7 & 16) == 0)) {
            {
            if ((var6 != 3)) {
                {
                (self->data[3] = NULL);
                (self->data[3] = J2C_NEWARR(int8_t, var4));
                ByteBuffer_getBuf(var3, self->data[3], 0, var4);
                }
            } else if ((!PrivGameData_binCnv(self, 4, var3, var4))) {
                {
                GameData_Dispose(self, var1);
                (var11 = false);
                return var11;
                }
            }
            }
        }
        }
    } else if ((PrivGameData_g == var5)) {
        {
        if (((var7 & 32) == 0)) {
            {
            if ((self->sprite != NULL)) {
                {
                SpriteData_Dispose(self->sprite, var1);
                (self->sprite = NULL);
                }
            }
            if ((var4 > 0)) {
                {
                (self->sprite = PrivSpriteData_new());
                j2c_virt_Init_3((void *)(self->sprite), var1, ByteBuffer_position(var3), var3);
                }
            }
            }
        }
        }
    } else if ((PrivGameData_h == var5)) {
        {
        (self->sound[self->iSoundCount] = NULL);
        int8_t * * var13 = self->sound;
        (var8 = self->iSoundCount);
        (var14 = ByteBuffer_get(var3));
        (var15 = ByteBuffer_get(var3));
        (var16 = ByteBuffer_get(var3));
        (var13[var8] = J2C_NEWARR(int8_t, ((((((var14 & 255) | ((var15 & 255) << 8)) | ((var16 & 255) << 16)) | ((ByteBuffer_get(var3) & 255) << 24)) ^ PrivGameData_m) ^ var2)));
        if ((self->sound[self->iSoundCount] != NULL)) {
            {
            if ((ByteBuffer_get(var3) == 0)) {
                {
                ByteBuffer_getBuf(var3, self->sound[self->iSoundCount], 0, (var4 - 5));
                }
            } else {
                {
                a_loadSound(touhouflowerstap_privData, ByteBuffer_position(var3), (var4 - 5), self->sound[self->iSoundCount]);
                }
            }
            (++self->iSoundCount);
            }
        }
        }
    }
    (var11 = true);
    return var11;
}

/* completo: 0 TODO */
GameData * PrivGameData_newGameDataInstance(void) {
    void * var0;
    if (PrivGameData_isPriv) {
        {
        (var0 = PrivGameData_new());
        }
    } else {
        {
        (var0 = GameData_new());
        }
    }
    return ((GameData *)(var0));
}

void PrivGameData__clinit(void) {
    PrivGameData_temporalFile_size = 7000000;
    PrivGameData_m = J2C_TODO("campo de objeto sem tipo", "m");
    PrivGameData_j = J2C_TODO("campo de objeto sem tipo", "j");
    PrivGameData_k = J2C_TODO("campo de objeto sem tipo", "k");
    PrivGameData_l = J2C_TODO("campo de objeto sem tipo", "l");
    PrivGameData_p = J2C_TODO("campo de objeto sem tipo", "p");
    PrivGameData_iext = J2C_TODO("campo de objeto sem tipo", "i");
    PrivGameData_q = J2C_TODO("campo de objeto sem tipo", "q");
    PrivGameData_r = J2C_TODO("campo de objeto sem tipo", "r");
    PrivGameData_n = J2C_TODO("campo de objeto sem tipo", "n");
    PrivGameData_o = J2C_TODO("campo de objeto sem tipo", "o");
    PrivGameData_f = J2C_TODO("campo de objeto sem tipo", "f");
    PrivGameData_c = J2C_TODO("campo de objeto sem tipo", "c");
    PrivGameData_b = J2C_TODO("campo de objeto sem tipo", "b");
    PrivGameData_d = J2C_TODO("campo de objeto sem tipo", "d");
    PrivGameData_e = J2C_TODO("campo de objeto sem tipo", "e");
    PrivGameData_g = J2C_TODO("campo de objeto sem tipo", "g");
    PrivGameData_h = J2C_TODO("campo de objeto sem tipo", "h");
    PrivGameData_isPriv = J2C_TODO("campo de objeto sem tipo", "a");
}

