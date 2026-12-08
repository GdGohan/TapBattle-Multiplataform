/* j2c v4: TCBMan_2 */
#include "j2c_all.h"

int32_t TCBMan_2_MD;
LogBuilder * TCBMan_2_loge;
void TCBMan_2___init(TCBMan_2 *self) {
    if (!self) return;
    if (Str_eq(AndroidData_privatee2, "originalpriv")) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (self->strDataFolder2 = Utility_getStringArrayFromO());
        }
    } else {
        {
        (self->strDataFolder2 = J2C_TODO("campo externo estatico", "GlobalH.dataFolder"));
        }
    }
}

TCBMan_2 *TCBMan_2_new(void) {
    TCBMan_2 *self = (TCBMan_2 *)J2C_OBJECT_CALLOC(1, sizeof(TCBMan_2));
    if (!self) return NULL;
    self->__cls = TCBMan_2_CLSID;
    TCBMan_2___init(self);
    return self;
}

/* completo: 0 TODO */
int8_t * TCBMan_2_$d2j$hex$3412bd5f$decode_B(const char * var0) {
    uint16_t * var4 = Str_toCharArray(var0);
    int8_t * var5 = J2C_NEWARR(int8_t, (Str_len(var0) / 2));
    for (int32_t var3 = 0; (var3 < J2C_ALEN(var5)); (++var3)) {
        {
        uint16_t var1 = var4[(var3 * 2)];
        uint16_t var2 = var4[((var3 * 2) + 1)];
        int32_t var6;
        if (((var1 >= '0') && (var1 <= '9'))) {
            {
            (var6 = (var1 - 48));
            }
        } else if (((var1 >= 'a') && (var1 <= 'f'))) {
            {
            (var6 = ((var1 - 97) + 10));
            }
        } else {
            {
            if (((var1 < 'A') || (var1 > 'F'))) {
                {
                if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_RuntimeException, (const char *)(NULL))))) return (int8_t *)0;   /* ninguem captura: sai como o Java (sem o crash) */
                }
            }
            (var6 = ((var1 - 65) + 10));
            }
        }
        int32_t var7;
        if (((var2 >= '0') && (var2 <= '9'))) {
            {
            (var7 = (var2 - 48));
            }
        } else if (((var2 >= 'a') && (var2 <= 'f'))) {
            {
            (var7 = ((var2 - 97) + 10));
            }
        } else {
            {
            if (((var2 < 'A') || (var2 > 'F'))) {
                {
                if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_RuntimeException, (const char *)(NULL))))) return (int8_t *)0;   /* ninguem captura: sai como o Java (sem o crash) */
                }
            }
            (var7 = ((var2 - 65) + 10));
            }
        }
        (var5[var3] = ((int8_t)((var7 | (var6 << 4)))));
        }
    }
    return var5;
}

/* parcial: 3 TODO */
int32_t * TCBMan_2_$d2j$hex$3412bd5f$decode_I(const char * var0) {
    int8_t * var2 = TCBMan_2_$d2j$hex$3412bd5f$decode_B(var0);
    ByteBuffer * var1 = J2C_TODO("API externa sem stub", "ByteBuffer.wrap");
    ByteBuffer_order(var1, J2C_TODO("campo de objeto sem tipo", "LITTLE_ENDIAN"));
    IntBuffer * var4 = ByteBuffer_asIntBuffer(var1);
    int32_t * var3 = J2C_NEWARR(int32_t, (J2C_ALEN(var2) / 4));
    IntBuffer_get(var4, var3);
    return var3;
}

/* parcial: 4 TODO */
int64_t * TCBMan_2_$d2j$hex$3412bd5f$decode_J(const char * var0) {
    int8_t * var2 = TCBMan_2_$d2j$hex$3412bd5f$decode_B(var0);
    ByteBuffer * var1 = J2C_TODO("API externa sem stub", "ByteBuffer.wrap");
    ByteBuffer_order(var1, J2C_TODO("campo de objeto sem tipo", "LITTLE_ENDIAN"));
    LongBuffer * var4 = J2C_TODO("API externa sem esse metodo", "ByteBuffer.asLongBuffer");
    int64_t * var3 = J2C_NEWARR(int64_t, (J2C_ALEN(var2) / 8));
    j2c_virt_get_1((void *)(var4), var3);
    return var3;
}

/* parcial: 4 TODO */
int16_t * TCBMan_2_$d2j$hex$3412bd5f$decode_S(const char * var0) {
    int8_t * var1 = TCBMan_2_$d2j$hex$3412bd5f$decode_B(var0);
    ByteBuffer * var2 = J2C_TODO("API externa sem stub", "ByteBuffer.wrap");
    ByteBuffer_order(var2, J2C_TODO("campo de objeto sem tipo", "LITTLE_ENDIAN"));
    ShortBuffer * var3 = ByteBuffer_asShortBuffer(var2);
    int16_t * var4 = J2C_NEWARR(int16_t, (J2C_ALEN(var1) / 2));
    J2C_TODO("API externa sem esse metodo", "ShortBuffer.get");
    return var4;
}

/* completo: 0 TODO */
void TCBMan_2_AddBP(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
}

/* completo: 0 TODO */
void TCBMan_2_AddBall(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    (var3 += TCBMan_2_GetBall(self, var1, var2));
    (var2 = ((var2 << 1) + 12445));
    (TCBManajer_ConfigData[var2] = ((int8_t)(var3)));
    (TCBManajer_ConfigData[(var2 + 1)] = ((int8_t)((var3 >> 8))));
}

/* completo: 0 TODO */
void TCBMan_2_AddBallLine(TCBMan_2 *self, GlobalWork * var1) {
    int32_t var2 = (TCBMan_2_GetBallLine(self, var1) + 1);
    (TCBManajer_ConfigData[12443] = ((int8_t)(var2)));
    (TCBManajer_ConfigData[12444] = ((int8_t)((var2 >> 8))));
}

/* completo: 0 TODO */
bool TCBMan_2_AddCard(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    bool var4 = false;
    (var2 += 11000);
    int8_t * var5 = TCBManajer_ConfigData;
    (var5[var2] = ((int8_t)((var5[var2] + var3))));
    if ((TCBManajer_ConfigData[var2] < 0)) {
        {
        (TCBManajer_ConfigData[var2] = 0);
        }
    }
    if ((TCBManajer_ConfigData[var2] > 11)) {
        {
        (TCBManajer_ConfigData[var2] = 11);
        (var4 = true);
        }
    }
    return var4;
}

/* completo: 0 TODO */
void TCBMan_2_AddRP(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
}

/* completo: 0 TODO */
void TCBMan_2_AddScore(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    int32_t * var4 = TCBManajer_Score;
    (var4[var2] += var3);
    if ((TCBManajer_Score[var2] > 9999900)) {
        {
        (TCBManajer_Score[var2] = 9999900);
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_AddTicket(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int16_t var3 = 9999;
    int32_t var4 = (TCBMan_2_GetTicket(self, var1) + var2);
    (var2 = var4);
    if ((var4 < 0)) {
        {
        (var2 = 0);
        }
    }
    if ((var2 > 9999)) {
        {
        (var2 = var3);
        }
    }
    (TCBManajer_ConfigData[12523] = ((int8_t)(var2)));
    (TCBManajer_ConfigData[12524] = ((int8_t)((var2 >> 8))));
}

/* completo: 0 TODO */
void TCBMan_2_AttackEnd(TCBMan_2 *self, GlobalWork * var1) {
    int32_t var2 = TCBManajer_tcbNow->_work[0];
    TCBMan_2_CmdClear(self, var1, var2);
    (TCBManajer_PlayerAttack[var2] = 0);
    (TCBManajer_CancelTime[var2] = 0);
    (TCBManajer_tcbNow->iHitStop = 0);
    (TCBManajer_DamageMove[var2] = 0);
    (TCBManajer_BulletAction[var2][0] = 0);
    (TCBManajer_PlayerAttack[var2] = 0);
    (TCBManajer_SpecialKind[var2] = 0);
    (TCBManajer_SpecialType[var2] = 0);
    (TCBManajer_RushCount[var2] = 0);
    (TCBManajer_OldLifeWait[var2] = 0);
    (TCBManajer_HitFocusTarget[var2] = (-1));
    if ((TCBManajer_iPlayMode == 2)) {
        {
        (TCBManajer_Life[var2] = TCBManajer_PlayerLife[var2]);
        (TCBManajer_Score[(1 - var2)] = 0);
        (TCBManajer_iScoreClearCounter = 0);
        }
    }
    if ((TCBMan_2_MissionLifeCheck(self, var1, var2, TCBManajer_iStage) != 0)) {
        {
        (TCBManajer_Life[var2] = TCBManajer_PlayerLife[var2]);
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_AutoCard(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4) {
    TCBMan_2_InitAutoCardBuf(self, var1, var3, var4, 0);
    (TCBManajer_iCardBufVal = 0);
    for ((var2 = 0); (var2 < 8); (++var2)) {
        {
        (TCBManajer_iCardWork[0][var2] = 0);
        (TCBManajer_iCardWork[1][var2] = 0);
        }
    }
    (TCBManajer_iCardAutoType = var4);
    (TCBManajer_iCardAutoCostMax = var3);
    (TCBManajer_iCardAutoBaseIndex = 0);
    (TCBManajer_iAC_Pos = 0);
    for ((var2 = 0); (var2 < 8); (++var2)) {
        {
        (TCBManajer_iAC_Cost[var2] = 0);
        (TCBManajer_iAC_Val[var2] = 0);
        (TCBManajer_iAC_Index[var2] = 0);
        }
    }
}

/* completo: 0 TODO */
int32_t TCBMan_2_AutoCardCheck(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int8_t var4 = 1;
    int32_t var3 = 0;
    int8_t var5;
    while (true) {
        {
        if ((var3 >= 8)) {
            {
            (var5 = 0);
            break;
            }
        }
        if ((TCBManajer_iCardWork[1][var3] == var2)) {
            {
            (var5 = var4);
            break;
            }
        }
        (++var3);
        }
    }
    return var5;
}

/* completo: 0 TODO */
bool TCBMan_2_AutoCardFinish(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    bool var5 = false;
    bool var4;
    if ((TCBManajer_iCardAutoBaseIndex < TCBManajer_iCardBufCount)) {
        {
        (var4 = var5);
        if (TCBMan_2_AutoCardSet(self, var1, TCBManajer_iCardAutoBaseIndex)) {
            {
            (TCBManajer_iAC_Pos = 0);
            (++TCBManajer_iCardAutoBaseIndex);
            (TCBManajer_iAC_Index[0] = TCBManajer_iCardAutoBaseIndex);
            (var4 = var5);
            }
        }
        }
    } else {
        {
        for (int32_t var3 = 0; (var3 < 8); (++var3)) {
            {
            TCBMan_2_SetCardNo(self, var1, var2, var3, TCBManajer_iCardWork[0][var3]);
            }
        }
        (var4 = true);
        }
    }
    return var4;
}

/* completo: 0 TODO */
void TCBMan_2_AutoCardFlash(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    if ((TCBManajer_iCardBufVal < var2)) {
        {
        (TCBManajer_iCardBufVal = var2);
        J2C_arraycopy(TCBManajer_iCardWork[1], 0, TCBManajer_iCardWork[0], 0, 8, sizeof(*(TCBManajer_iCardWork[0])));
        }
    }
}

/* completo: 0 TODO */
bool TCBMan_2_AutoCardSet(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int32_t var6 = TCBManajer_iAC_Index[TCBManajer_iAC_Pos];
    int32_t var4 = TCBManajer_iAC_Cost[TCBManajer_iAC_Pos];
    int32_t var5 = TCBManajer_iAC_Val[TCBManajer_iAC_Pos];
    int32_t var3 = TCBManajer_iAC_Index[TCBManajer_iAC_Pos];
    bool var8;
    while (true) {
        {
        if ((var3 >= TCBManajer_iCardBufCount)) {
            {
            (TCBManajer_iCardWork[1][TCBManajer_iAC_Pos] = 0);
            TCBMan_2_AutoCardFlash(self, var1, var5);
            (--TCBManajer_iAC_Pos);
            if ((TCBManajer_iAC_Pos <= 0)) {
                {
                (var8 = true);
                }
            } else {
                {
                (var8 = false);
                }
            }
            break;
            }
        }
        (TCBManajer_iCardWork[1][TCBManajer_iAC_Pos] = TCBManajer_iCardBuf[var3]);
        int16_t var7 = ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 48)) + (TCBManajer_bCardLevelBuf[var3] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 48)) + (TCBManajer_bCardLevelBuf[var3] << 1))] & 255))));
        switch (TCBManajer_iCardAutoType) {
        case 0:
            (var2 = (((((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 50)) + (TCBManajer_bCardLevelBuf[var3] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 50)) + (TCBManajer_bCardLevelBuf[var3] << 1))] & 255)))) + ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 52)) + (TCBManajer_bCardLevelBuf[var3] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 52)) + (TCBManajer_bCardLevelBuf[var3] << 1))] & 255))))) + (((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 6)) + (TCBManajer_bCardLevelBuf[var3] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 6)) + (TCBManajer_bCardLevelBuf[var3] << 1))] & 255)))) << 9)) + (((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 12)) + (TCBManajer_bCardLevelBuf[var3] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 12)) + (TCBManajer_bCardLevelBuf[var3] << 1))] & 255)))) << 9)));
            break;
        case 1:
            (var2 = (((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 50)) + (TCBManajer_bCardLevelBuf[var3] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 50)) + (TCBManajer_bCardLevelBuf[var3] << 1))] & 255)))) + (((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 6)) + (TCBManajer_bCardLevelBuf[var3] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 6)) + (TCBManajer_bCardLevelBuf[var3] << 1))] & 255)))) * 1000)));
            break;
        default:
            (var2 = (((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 52)) + (TCBManajer_bCardLevelBuf[var3] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 52)) + (TCBManajer_bCardLevelBuf[var3] << 1))] & 255)))) + (((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 12)) + (TCBManajer_bCardLevelBuf[var3] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 12)) + (TCBManajer_bCardLevelBuf[var3] << 1))] & 255)))) * 1000)));
        }
        if (((var4 + var7) <= TCBManajer_iCardAutoCostMax)) {
            {
            (var3 = (var6 + 1));
            if ((TCBManajer_iAC_Pos < 7)) {
                {
                (TCBManajer_iAC_Index[TCBManajer_iAC_Pos] = var3);
                (++TCBManajer_iAC_Pos);
                (TCBManajer_iAC_Cost[TCBManajer_iAC_Pos] = (var4 + var7));
                (TCBManajer_iAC_Val[TCBManajer_iAC_Pos] = (var2 + var5));
                (TCBManajer_iAC_Index[TCBManajer_iAC_Pos] = var3);
                }
            } else {
                {
                (TCBManajer_iAC_Index[TCBManajer_iAC_Pos] = var3);
                TCBMan_2_AutoCardFlash(self, var1, (var5 + var2));
                (TCBManajer_iCardWork[1][TCBManajer_iAC_Pos] = 0);
                }
            }
            (var8 = false);
            break;
            }
        }
        if (((var4 + var7) > TCBManajer_iCardAutoCostMax)) {
            {
            (TCBManajer_iCardWork[1][TCBManajer_iAC_Pos] = 0);
            TCBMan_2_AutoCardFlash(self, var1, var5);
            (TCBManajer_iAC_Index[TCBManajer_iAC_Pos] = (var6 + 1));
            (var8 = false);
            break;
            }
        }
        (++var3);
        }
    }
    return var8;
}

/* completo: 0 TODO */
void TCBMan_2_BuyAppFree(TCBMan_2 *self, GlobalWork * var1) {
    (TCBManajer_ConfigData[12534] = 1);
    TCBMan_2__FILESave(self, var1);
}

/* completo: 0 TODO */
void TCBMan_2_BuyCardPack(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int32_t var3 = ((var2 / 8) + 12535);
    int8_t * var4 = TCBManajer_ConfigData;
    (var4[var3] = ((int8_t)((var4[var3] | (1 << (var2 % 8))))));
    TCBMan_2__FILESave(self, var1);
}

/* completo: 0 TODO */
void TCBMan_2_BuyCharctor(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    (TCBManajer_ConfigData[(((var2 * 100) + 30) + 1)] = 1);
    (TCBManajer_ConfigData[(((var2 * 100) + 30) + 85)] = 1);
    TCBMan_2__FILESave(self, var1);
}

/* completo: 0 TODO */
bool TCBMan_2_CPUNoCheck(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    bool var6 = false;
    int16_t * var7 = self->pGameData->piGameData;
    int32_t var3 = self->pGameData->piGameDataPos[145];
    int32_t var4 = self->pGameData->piGameDataXSize[145];
    bool var5 = var6;
    if ((var7[(var3 + 0)] != var2)) {
        {
        (var7 = self->pGameData->piGameData);
        (var3 = self->pGameData->piGameDataPos[145]);
        (var4 = self->pGameData->piGameDataXSize[145]);
        if ((var7[((var3 + 0) + 1)] == var2)) {
            {
            (var5 = var6);
            }
        } else {
            {
            (var5 = var6);
            if ((TCBManajer_PlayerType[0] != var2)) {
                {
                (var5 = true);
                }
            }
            }
        }
        }
    }
    return var5;
}

/* completo: 0 TODO */
void TCBMan_2_CREATE_STRING(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4, int32_t var5, int32_t var6, int32_t var7, int32_t var8, int32_t var9, int32_t var10, int32_t var11, int32_t var12, int32_t var13, int32_t var14, int32_t var15, int32_t var16) {
    int32_t var17 = 0;
    int32_t var18;
    int32_t var19;
    int32_t var20;
    int32_t var21;
    int16_t * var23;
    for ((var18 = 0); (var18 < var2); (++var18)) {
        {
        (var23 = self->pGameData->piGameData);
        (var19 = self->pGameData->piGameDataPos[7]);
        (var20 = self->pGameData->piGameDataXSize[7]);
        int16_t var28 = var23[((var19 + 0) + var17)];
        (var23 = self->pGameData->piGameData);
        (var19 = self->pGameData->piGameDataPos[7]);
        (var21 = self->pGameData->piGameDataXSize[7]);
        (var17 += ((((var28 & 255) << 8) | (var23[(((var19 + 0) + var17) + 1)] & 255)) + 2));
        }
    }
    int32_t var22;
    {
    (var23 = self->pGameData->piGameData);
    (var2 = self->pGameData->piGameDataPos[7]);
    (var18 = self->pGameData->piGameDataXSize[7]);
    int16_t var26 = var23[((var2 + 0) + var17)];
    (var23 = self->pGameData->piGameData);
    (var18 = self->pGameData->piGameDataPos[7]);
    (var19 = self->pGameData->piGameDataXSize[7]);
    (var22 = ((var23[(((var18 + 0) + var17) + 1)] & 255) | ((var26 & 255) << 8)));
    (var17 += 2);
    (var20 = var8);
    if (((var7 & 128) != 0)) {
        {
        (var19 = ((240 - ((var16 * var22) / 2)) << 16));
        (var2 = var8);
        if ((var8 == 0)) {
            {
            (var2 = var19);
            }
        }
        (var20 = var2);
        if ((var10 == 0)) {
            {
            int8_t var27 = 0;
            (var21 = var17);
            (var18 = var17);
            (var17 = var2);
            (var2 = var27);
            (var10 = var19);
            while (true) {
                {
                (var8 = var10);
                (var19 = var2);
                (var20 = var17);
                if ((var2 >= var22)) {
                    {
                    goto J2C_BRK_1;
                    }
                }
                (var8 = (var21 + 1));
                (var23 = self->pGameData->piGameData);
                (var19 = self->pGameData->piGameDataPos[7]);
                (var18 = self->pGameData->piGameDataXSize[7]);
                (var19 = (var23[((var21 + var19) + 0)] & 255));
                if ((var19 != 32)) {
                    {
                    TCB * var24 = TCBMan_2__TaskMake(self, var1, 805, var3);
                    (var24->_work[0] = var4);
                    int32_t * var30 = var24->_work;
                    int16_t * var25 = self->pGameData->piGameData;
                    (var18 = self->pGameData->piGameDataPos[8]);
                    (var20 = self->pGameData->piGameDataXSize[8]);
                    (var30[1] = (var25[((var19 + var18) + 0)] + var5));
                    (var24->_work[2] = var6);
                    (var24->_work[3] = var7);
                    (var24->_work[4] = var17);
                    (var24->_work[5] = var9);
                    (var24->_work[6] = var10);
                    (var24->_work[7] = var11);
                    (var24->_work[8] = var12);
                    (var24->_work[9] = var13);
                    (var24->_work[10] = var14);
                    (var24->_work[11] = var15);
                    }
                }
                (var19 = (var17 + (var16 << 16)));
                (var17 = var10);
                if ((var19 != var10)) {
                    {
                    (var17 = (var10 + (var16 << 16)));
                    }
                }
                (++var2);
                (var21 = var8);
                (var10 = var17);
                (var18 = var8);
                (var17 = var19);
                }
            }
            }
        }
        }
    }
    (var19 = 0);
    (var8 = var10);
    }
    J2C_BRK_1:;
    for ((var18 = var17); (var19 < var22); (var8 = var2)) {
        {
        (var23 = self->pGameData->piGameData);
        (var10 = self->pGameData->piGameDataPos[7]);
        (var2 = self->pGameData->piGameDataXSize[7]);
        (var17 = (var23[((var10 + 0) + var18)] & 255));
        if ((var17 != 32)) {
            {
            TCB * var31 = TCBMan_2__TaskMake(self, var1, 805, var3);
            (var31->_work[0] = var4);
            int32_t * var29 = var31->_work;
            (var23 = self->pGameData->piGameData);
            (var10 = self->pGameData->piGameDataPos[8]);
            (var2 = self->pGameData->piGameDataXSize[8]);
            (var29[1] = (var23[((var17 + var10) + 0)] + var5));
            (var31->_work[2] = var6);
            (var31->_work[3] = var7);
            (var31->_work[4] = var20);
            (var31->_work[5] = var9);
            (var31->_work[6] = var8);
            (var31->_work[7] = var11);
            (var31->_work[8] = var12);
            (var31->_work[9] = var13);
            (var31->_work[10] = var14);
            (var31->_work[11] = var15);
            }
        }
        (var20 += (var16 << 16));
        (var2 = var8);
        if ((var20 != var8)) {
            {
            (var2 = (var8 + (var16 << 16)));
            }
        }
        (++var18);
        (++var19);
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_CardGDTString(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4, int32_t var5, int32_t var6, int32_t var7, int32_t var8, int32_t var9, int32_t var10, int32_t var11) {
    TCBMan_2_SetString(self, var1, var4, var3, var2, 1, var5, var6, var7, var8, var9, var10, var11, 0);
}

/* completo: 0 TODO */
int32_t TCBMan_2_CardPutCheck(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    int8_t var6 = 0;
    int32_t var4 = 0;
    int8_t var5;
    while (true) {
        {
        (var5 = var6);
        if ((var4 >= 8)) {
            {
            break;
            }
        }
        if ((TCBMan_2_GetCardNo(self, var1, var2, var4) == var3)) {
            {
            (var5 = 1);
            break;
            }
        }
        (++var4);
        }
    }
    return var5;
}

/* completo: 0 TODO */
void TCBMan_2_CardPutClear(TCBMan_2 *self, GlobalWork * var1) {
    for (int32_t var2 = 0; (var2 < 90); (++var2)) {
        {
        for (int32_t var3 = 0; (var3 < 8); (++var3)) {
            {
            TCBMan_2_SetCardNo(self, var1, var2, var3, 0);
            }
        }
        }
    }
}

/* completo: 0 TODO */
int32_t TCBMan_2_CardPutCount(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int32_t var4 = 0;
    int32_t var5;
    for (int32_t var3 = 0; (var3 < 8); (var4 = var5)) {
        {
        (var5 = var4);
        if ((TCBMan_2_GetCardNo(self, var1, var2, var3) != 0)) {
            {
            (var5 = (var4 + 1));
            }
        }
        (++var3);
        }
    }
    return var4;
}

/* completo: 0 TODO */
void TCBMan_2_CardRefresh(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    for (int32_t var3 = 0; (var3 < 8); (++var3)) {
        {
        if ((TCBManajer_ConfigData[(TCBMan_2_GetCardNo(self, var1, var2, var3) + 11000)] == 0)) {
            {
            TCBMan_2_SetCardNo(self, var1, var2, var3, 0);
            }
        }
        }
    }
}

/* completo: 0 TODO */
bool TCBMan_2_CharGDTString(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4, int32_t var5, int32_t var6, int32_t var7, int32_t var8, int32_t var9, int32_t var10) {
    TCBMan_2_SetString(self, var1, var3, 0, var2, 3, var4, var5, var6, var7, var8, var9, var10, 0);
    return true;
}

/* completo: 0 TODO */
int32_t TCBMan_2_CharOpen(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int8_t var3 = 1;
    (var2 = (((var2 * 100) + 30) + 85));
    int8_t var4;
    if ((TCBManajer_ConfigData[var2] != 0)) {
        {
        (var4 = 0);
        }
    } else {
        {
        (TCBManajer_ConfigData[var2] = 1);
        (var4 = var3);
        }
    }
    return var4;
}

/* completo: 0 TODO */
bool TCBMan_2_Check2Byte(TCBMan_2 *self, int32_t var1) {
    bool var2;
    if ((((var1 >= 32) && ((var1 < 128) || (var1 > 160))) && (var1 < 224))) {
        {
        (var2 = false);
        }
    } else {
        {
        (var2 = true);
        }
    }
    return var2;
}

/* completo: 0 TODO */
bool TCBMan_2_CheckBack(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4) {
    bool var6 = true;
    bool var5;
    if ((!TCBManajer_bDrawLoading)) {
        {
        if (((((var2 > (-10)) && (var2 < 100)) && (var3 > 0)) && (var3 < 48))) {
            {
            (var5 = var6);
            if ((var4 != 0)) {
                {
                return var5;
                }
            }
            }
        }
        if (TCBManajer_bBackKeyPush) {
            {
            (var5 = var6);
            if ((TCBManajer_iBackKeyType == 0)) {
                {
                return var5;
                }
            }
            }
        }
        if (((TCBManajer_bBackKeyPush && (TCBManajer_iBackKeyType == 1)) && TCBManajer_bPause)) {
            {
            (var5 = var6);
            return var5;
            }
        }
        }
    }
    (var5 = false);
    return var5;
}

/* completo: 0 TODO */
bool TCBMan_2_CheckBall(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4, int32_t var5, int32_t var6, int32_t var7, int32_t var8, int32_t var9, int32_t var10, int32_t var11, bool var12) {
    bool var13 = false;
    (var11 = TCBMan_2_GetBallLine(self, var1));
    if ((var11 >= 11)) {
        {
        (var12 = false);
        }
    } else {
        {
        for ((var3 = 0); (var3 < 7); (++var3)) {
            {
            (TCBManajer_BallGetCount[var3] = 0);
            }
        }
        if (((TCBMan_2_isMission(self, var1) == 0) && (TCBManajer_iPlayMode != 8))) {
            {
            if ((var9 > 7)) {
                {
                (var12 = false);
                }
            } else {
                {
                (TCBManajer_BallGetCount[(var9 - 1)] = 1);
                (var12 = true);
                }
            }
            }
        } else {
            {
            (var9 = (var11 * 7));
            (var3 = 0);
            while (true) {
                {
                (var12 = var13);
                if ((var3 >= 7)) {
                    {
                    break;
                    }
                }
                (var12 = var13);
                if ((var11 >= TCBMan_2_GetBall(self, var1, var3))) {
                    {
                    (var12 = var13);
                    if ((((int16_t)((((self->pGameData->piGameData[((self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153])) + 1)] & 255) << 8) | (self->pGameData->piGameData[(self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153]))] & 255)))) == (var2 + 1))) {
                        {
                        {
                        if ((((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153])) + 2) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153])) + 2)] & 255)))) != 0)) {
                            {
                            (var12 = var13);
                            if ((((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153])) + 2) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153])) + 2)] & 255)))) != (var4 + 1))) {
                                {
                                goto J2C_BRK_1;
                                }
                            }
                            }
                        }
                        if ((((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153])) + 4) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153])) + 4)] & 255)))) != 0)) {
                            {
                            (var12 = var13);
                            if (((((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153])) + 4) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153])) + 4)] & 255)))) * 100) > var5)) {
                                {
                                goto J2C_BRK_1;
                                }
                            }
                            }
                        }
                        if ((((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153])) + 6) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153])) + 6)] & 255)))) != 0)) {
                            {
                            (var12 = var13);
                            if ((((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153])) + 6) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153])) + 6)] & 255)))) > var6)) {
                                {
                                goto J2C_BRK_1;
                                }
                            }
                            }
                        }
                        if ((((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153])) + 8) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153])) + 8)] & 255)))) != 0)) {
                            {
                            (var12 = var13);
                            if ((var7 == 1)) {
                                {
                                goto J2C_BRK_1;
                                }
                            }
                            }
                        }
                        if ((((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153])) + 10) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153])) + 10)] & 255)))) != 0)) {
                            {
                            (var12 = var13);
                            if ((((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153])) + 10) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153])) + 10)] & 255)))) <= var8)) {
                                {
                                goto J2C_BRK_1;
                                }
                            }
                            }
                        }
                        if ((((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153])) + 16) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153])) + 16)] & 255)))) != 0)) {
                            {
                            (var12 = var13);
                            if ((var10 != 8)) {
                                {
                                goto J2C_BRK_1;
                                }
                            }
                            }
                        }
                        if ((((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153])) + 16) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[153] + (((var9 + var3) << 1) * self->pGameData->piGameDataXSize[153])) + 16)] & 255)))) == 0)) {
                            {
                            (var12 = var13);
                            if ((var10 == 8)) {
                                {
                                goto J2C_BRK_1;
                                }
                            }
                            }
                        }
                        (TCBManajer_BallGetCount[var3] = 1);
                        (var12 = true);
                        }
                        J2C_BRK_1:;
                        }
                    }
                    }
                }
                (++var3);
                (var13 = var12);
                }
            }
            }
        }
        }
    }
    return var12;
}

/* completo: 0 TODO */
bool TCBMan_2_CheckBallLine(TCBMan_2 *self, GlobalWork * var1) {
    bool var4 = false;
    int32_t var3 = TCBMan_2_GetBallLine(self, var1);
    int32_t var2 = 0;
    while (true) {
        {
        if ((var2 >= 7)) {
            {
            (var4 = true);
            break;
            }
        }
        if ((var3 >= TCBMan_2_GetBall(self, var1, var2))) {
            {
            break;
            }
        }
        (++var2);
        }
    }
    return var4;
}

/* completo: 0 TODO */
bool TCBMan_2_CheckCardFiles(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    bool var3;
    if (((var2 >= 0) && Utility_checkFile(var1->context, J2C_concat(J2C_concat(self->strDataFolder2[16], Utility_InttoString(3, var2)), ".pac")))) {
        {
        (var3 = true);
        }
    } else {
        {
        (var3 = false);
        }
    }
    return var3;
}

/* completo: 0 TODO */
bool TCBMan_2_CheckCardPackFiles(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    bool var4 = false;
    int32_t var3 = 0;
    while (true) {
        {
        if ((var3 >= 10)) {
            {
            (var4 = true);
            break;
            }
        }
        if ((!TCBMan_2_CheckCardFiles(self, var1, (((var2 * 10) + 1) + var3)))) {
            {
            break;
            }
        }
        (++var3);
        }
    }
    return var4;
}

/* completo: 0 TODO */
bool TCBMan_2_CheckCharctorFiles(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    bool var4 = false;
    bool var3;
    if ((var2 < 0)) {
        {
        (var3 = var4);
        }
    } else {
        {
        (var3 = var4);
        if (Utility_checkFile(var1->context, J2C_concat(J2C_concat(self->strDataFolder2[6], Utility_InttoString(2, var2)), ".pac"))) {
            {
            (var3 = var4);
            if (Utility_checkFile(var1->context, J2C_concat(J2C_concat(self->strDataFolder2[7], Utility_InttoString(2, var2)), ".pac"))) {
                {
                (var3 = var4);
                if (Utility_checkFile(var1->context, J2C_concat(J2C_concat(self->strDataFolder2[8], Utility_InttoString(4, var2)), ".pac"))) {
                    {
                    (var3 = true);
                    }
                }
                }
            }
            }
        }
        }
    }
    return var3;
}

/* completo: 0 TODO */
bool TCBMan_2_CheckDefaultCharctor(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    bool var5 = false;
    int32_t var3 = 0;
    bool var4;
    while (true) {
        {
        (var4 = var5);
        if ((var3 >= self->pGameData->piGameDataYSize[158])) {
            {
            break;
            }
        }
        if ((self->pGameData->piGameData[(self->pGameData->piGameDataPos[158] + (self->pGameData->piGameDataXSize[158] * var3))] == var2)) {
            {
            (var4 = true);
            break;
            }
        }
        (++var3);
        }
    }
    return var4;
}

/* completo: 0 TODO */
bool TCBMan_2_CheckDownBtn(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4) {
    bool var5;
    if ((((((var2 > 410) && (var2 < 480)) && (var3 > 280)) && (var3 < 320)) && (var4 != 0))) {
        {
        (var5 = true);
        }
    } else {
        {
        (var5 = false);
        }
    }
    return var5;
}

/* completo: 0 TODO */
bool TCBMan_2_CheckRightBtn(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4) {
    bool var5;
    if ((((((var2 > 410) && (var2 < 480)) && (var3 > 0)) && (var3 < 40)) && (var4 != 0))) {
        {
        (var5 = true);
        }
    } else {
        {
        (var5 = false);
        }
    }
    return var5;
}

/* completo: 0 TODO */
void TCBMan_2_ChrSePlay(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    if (((TCBManajer_objExec != NULL) && (TCBManajer_objExec->se >= 0))) {
        {
        if ((var2 == 1)) {
            {
            ObjReq * var3 = TCBManajer_objExec;
            (var3->se += self->ChrSoundCount[3]);
            }
        }
        (TCBManajer_iReqSENo = TCBManajer_objExec->se);
        TCBMan_2_PushSE(self, var1, TCBManajer_objExec->se);
        (TCBManajer_objExec->se = (-1));
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_ClearCharDL(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    (TCBManajer_ConfigData[(((var2 * 100) + 30) + 2)] = 0);
    (TCBManajer_ConfigData[(((var2 * 100) + 30) + 3)] = 0);
    TCBMan_2__FILESave(self, var1);
}

/* completo: 0 TODO */
void TCBMan_2_ClearCharDLALL(TCBMan_2 *self, GlobalWork * var1) {
    for (int32_t var2 = 0; (var2 < 90); (++var2)) {
        {
        (TCBManajer_ConfigData[(((var2 * 100) + 30) + 2)] = 0);
        (TCBManajer_ConfigData[(((var2 * 100) + 30) + 3)] = 0);
        }
    }
    TCBMan_2__FILESave(self, var1);
}

/* completo: 0 TODO */
void TCBMan_2_ClearDLInit(TCBMan_2 *self, GlobalWork * var1) {
    if ((TCBManajer_ConfigData[1] != 0)) {
        {
        (TCBManajer_ConfigData[1] = 0);
        TCBMan_2__FILESave(self, var1);
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_CmdClear(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    for (int32_t var3 = 0; (var3 < 4); (++var3)) {
        {
        (TCBManajer_KeyBuf[var2][var3] = 0);
        (TCBManajer_KeyBufTime[var2][var3] = 0);
        }
    }
    (TCBManajer_Dash[var2] = 0);
    (TCBManajer_Footwork[var2] = 0);
}

/* completo: 0 TODO */
void TCBMan_2_CopySentenceToConfigData(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
}

/* completo: 0 TODO */
void TCBMan_2_CreateCamera(TCBMan_2 *self, GlobalWork * var1) {
    TCBMan_2_DeleteCamera(self, var1);
    TCBMan_2__TaskMake(self, var1, 630, 12544);
    TCBMan_2__TaskMake(self, var1, 519, 12544);
    TCBMan_2__TaskMake(self, var1, 28, 12544);
    (TCBMan_2__TaskMake(self, var1, 30, 12545)->_work[10] = 9);
    TCB * var2 = TCBMan_2__TaskMake(self, var1, 26, 12545);
    (var2->_work[10] = 299);
    (var2->_work[11] = 0);
}

/* completo: 0 TODO */
bool TCBMan_2_CreateFramebuffer(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    bool var5 = false;
    bool var4 = var5;
    if ((var2 > 0)) {
        {
        if ((var3 <= 0)) {
            {
            (var4 = var5);
            }
        } else {
            {
            TCBMan_2_ReleaseFramebuffer(self, var1);
            (self->osb = offscreen_new());
            if (offscreen_Init(self->osb, var1->gl, var2, var3)) {
                {
                (var4 = true);
                }
            } else {
                {
                TCBMan_2_ReleaseFramebuffer(self, var1);
                (var4 = var5);
                }
            }
            }
        }
        }
    }
    return var4;
}

/* completo: 0 TODO */
void TCBMan_2_CreateGamepad(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    TCBMan_2__TKilx(self, var1, 12656, 12703);
    TCB * var4;
    if ((TCBManajer_iControlType[TCBManajer_iPlayerNo] != 2)) {
        {
        (var4 = TCBMan_2__TaskMake(self, var1, 37, 12660));
        (var4->_work[0] = 12288);
        (var4->_work[1] = var2);
        }
    } else {
        {
        TCB * var3 = TCBMan_2__TaskMake(self, var1, 37, 12660);
        (var3->_work[0] = 12288);
        (var3->_work[1] = var2);
        (var4 = TCBMan_2__TaskMake(self, var1, 32, 12657));
        (var4->_work[2] = var2);
        (var4->_work[3] = (1 - var2));
        }
    }
}

/* completo: 0 TODO */
TCB * TCBMan_2_CreatePanel(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4, int32_t var5, int32_t var6, int32_t var7, int32_t var8, int32_t var9, int32_t var10, int32_t var11, int32_t var12, int32_t var13, int32_t var14, int32_t var15, int32_t var16) {
    TCB * var17 = TCBMan_2__TaskMake(self, var1, 805, var2);
    (var17->_work[0] = var3);
    (var17->_work[1] = var4);
    (var17->_work[2] = var5);
    (var17->_work[3] = var6);
    (var17->_work[4] = var7);
    (var17->_work[5] = var8);
    (var17->_work[6] = var9);
    (var17->_work[7] = var10);
    (var17->_work[8] = var11);
    (var17->_work[9] = var12);
    (var17->_work[10] = var13);
    (var17->_work[11] = var14);
    (var17->_work[12] = var15);
    (var17->_work[13] = var16);
    return var17;
}

/* completo: 0 TODO */
TCB * TCBMan_2_CreatePanelSingle(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4, int32_t var5, int32_t var6, int32_t var7, int32_t var8) {
    TCB * var9 = TCBMan_2__TaskMake(self, var1, 805, var2);
    (var9->_work[0] = var3);
    (var9->_work[1] = var4);
    (var9->_work[2] = var5);
    (var9->_work[3] = var6);
    (var9->_work[4] = (var7 << 16));
    (var9->_work[5] = (var8 << 16));
    (var9->_work[6] = 0);
    (var9->_work[7] = 0);
    (var9->_work[8] = 0);
    (var9->_work[9] = 0);
    (var9->_work[10] = 0);
    (var9->_work[11] = 0);
    (var9->_work[12] = 0);
    (var9->_work[13] = 0);
    return var9;
}

/* completo: 0 TODO */
void TCBMan_2_CreatePlayer(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    (TCBManajer_SynchroTamePer[var2] = 100);
    TCB * var4 = TCBMan_2__TaskMake(self, var1, 863, ((var2 + 1) + 13568));
    (var4->_work[0] = var2);
    (TCBManajer_tcbPlayer[var2] = var4);
    (TCBMan_2__TaskMake(self, var1, 936, (var2 + 13696))->_work[0] = var2);
    (TCBMan_2__TaskMake(self, var1, 939, (var2 + 13696))->_work[0] = var2);
    (TCBManajer_iTCBReqNum[var2] = 0);
    (TCBManajer_BulletNum[var2] = 0);
    (TCBManajer_PlayerKey[var2] = 0);
    (TCBManajer_DamageMove[var2] = 0);
    (TCBManajer_ComboCount[var2] = 0);
    (TCBManajer_HitActNo[var2] = (-1));
    (TCBManajer_DamageIndex[var2] = 0);
    (TCBManajer_DamageType[var2] = 0);
    (TCBManajer_OldLifeWait[var2] = 0);
    (TCBManajer_BulletAction[var2][0] = 0);
    (TCBManajer_OldLifeSet[var2] = false);
    (TCBManajer_ThrowDamage[var2] = false);
    (TCBManajer_SpecialType[var2] = 0);
    TCBMan_2_CmdClear(self, var1, var2);
    int32_t var3;
    for ((var3 = 0); (var3 < 63); (++var3)) {
        {
        if ((var3 == 62)) {
            {
            (var4 = TCBMan_2__TaskMake(self, var1, 976, (var2 + 13696)));
            }
        } else {
            {
            (var4 = TCBMan_2__TaskMake(self, var1, 976, ((var2 + 13696) + 2)));
            }
        }
        (var4->_work[0] = var2);
        (var4->_work[1] = var3);
        (TCBManajer_tcbAura[var2][var3] = var4);
        (TCBManajer_AuraAction[var2][var3] = 0);
        }
    }
    for ((var3 = 0); (var3 < 30); (++var3)) {
        {
        (var4 = TCBMan_2__TaskMake(self, var1, 978, (var2 + 13696)));
        (var4->_work[0] = var2);
        (var4->_work[1] = var3);
        (TCBManajer_BubbleAction[var2][var3] = 0);
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_CreateValueObject(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4, int32_t var5, int32_t var6, int32_t var7, int32_t var8, int32_t var9, int32_t var10) {
    TCB * var11 = TCBMan_2__TaskMake(self, var1, 829, var2);
    (var11->_work[0] = (var3 << 16));
    (var11->_work[1] = (var4 << 16));
    (var11->_work[2] = var5);
    (var11->_work[3] = var6);
    (var11->_work[4] = (var7 << 16));
    (var11->_work[5] = var8);
    (var11->_work[6] = var9);
    (var11->_work[7] = var10);
    (var11->_work[8] = 5);
    (var11->_work[9] = 0);
}

/* completo: 0 TODO */
void TCBMan_2_CreateValueObjectB(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4, int32_t var5, int32_t var6, int32_t var7, int32_t var8, int32_t var9, int32_t var10, int32_t var11, int32_t var12) {
    TCB * var13 = TCBMan_2__TaskMake(self, var1, 829, var2);
    (var13->_work[0] = (var3 << 16));
    (var13->_work[1] = (var4 << 16));
    (var13->_work[2] = var5);
    (var13->_work[3] = var6);
    (var13->_work[4] = (var7 << 16));
    (var13->_work[5] = var8);
    (var13->_work[6] = var9);
    (var13->_work[7] = var10);
    (var13->_work[8] = var11);
    (var13->_work[9] = var12);
}

/* completo: 0 TODO */
void TCBMan_2_CreateWipeInOut(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int16_t var3 = 1;
    if ((var2 != 1)) {
        {
        (var3 = 254);
        }
    }
    (TCBManajer_iFade = var3);
    (TCBMan_2__TaskMake(self, var1, 831, 57344)->_work[0] = var2);
    (TCBManajer_iFadeR = 0);
    (TCBManajer_iFadeG = 0);
    (TCBManajer_iFadeB = 0);
}

/* completo: 0 TODO */
void TCBMan_2_DL_ClearData(TCBMan_2 *self, GlobalWork * var1) {
    Downloader_Clear(Downloader_getInstance());
}

/* completo: 0 TODO */
int8_t * TCBMan_2_DL_GetData(TCBMan_2 *self, GlobalWork * var1) {
    return Downloader_GetData(Downloader_getInstance());
}

/* completo: 0 TODO */
int32_t TCBMan_2_DL_GetError(TCBMan_2 *self, GlobalWork * var1) {
    return 0;
}

/* completo: 0 TODO */
int32_t TCBMan_2_DL_GetSize(TCBMan_2 *self, GlobalWork * var1) {
    return Downloader_GetSize(Downloader_getInstance());
}

/* completo: 0 TODO */
bool TCBMan_2_DL_IsDownload(TCBMan_2 *self, GlobalWork * var1) {
    return Downloader_isDownload(Downloader_getInstance());
}

/* completo: 0 TODO */
void TCBMan_2_DL_SetAPI(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    Downloader_SetAPI(Downloader_getInstance(), 0);
}

/* completo: 0 TODO */
void TCBMan_2_DL_SetURL(TCBMan_2 *self, GlobalWork * var1, const char * var2) {
    Downloader_SetURL(Downloader_getInstance(), var2);
}

/* completo: 0 TODO */
void TCBMan_2_DamageEnd(TCBMan_2 *self, GlobalWork * var1) {
    int32_t var2 = TCBManajer_tcbNow->_work[0];
    (TCBManajer_PlayerAttack[var2] = 0);
    (TCBManajer_SpecialKind[var2] = 0);
    (TCBManajer_SpecialType[var2] = 0);
    (TCBManajer_OldLifeWait[var2] = 0);
    (TCBManajer_DamageType[var2] = 0);
    (TCBManajer_DamageIndex[var2] = 0);
    (TCBManajer_ComboCount[(1 - var2)] = 0);
    (TCBManajer_HitActNo[var2] = (-1));
    (TCBManajer_BulletAction[var2][0] = 0);
    (TCBManajer_ThrowDamage[var2] = false);
    (TCBManajer_DamageWall[var2] = false);
    (TCBManajer_DamageHitSpecialType[var2] = 20);
    (TCBManajer_HitFocusTarget[var2] = (-1));
    if ((TCBManajer_iPlayMode == 2)) {
        {
        (TCBManajer_Life[var2] = TCBManajer_PlayerLife[var2]);
        (TCBManajer_Score[(1 - var2)] = 0);
        (TCBManajer_iScoreClearCounter = 0);
        }
    }
    if ((TCBMan_2_MissionLifeCheck(self, var1, var2, TCBManajer_iStage) != 0)) {
        {
        (TCBManajer_Life[var2] = TCBManajer_PlayerLife[var2]);
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_DebugSetLevel(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    (var2 = (((var2 * 100) + 30) + 53));
    (var3 = ((var3 + 1) * 1000));
    (TCBManajer_ConfigData[var2] = ((int8_t)((var3 >> 16))));
    (TCBManajer_ConfigData[(var2 + 1)] = ((int8_t)((var3 >> 8))));
    (TCBManajer_ConfigData[(var2 + 2)] = ((int8_t)(var3)));
    TCBMan_2__FILESave(self, var1);
}

/* completo: 0 TODO */
void TCBMan_2_DeleteCamera(TCBMan_2 *self, GlobalWork * var1) {
    TCBMan_2__TKilx(self, var1, 12544, 12568);
}

/* completo: 0 TODO */
void TCBMan_2_DeleteeGamepad(TCBMan_2 *self, GlobalWork * var1) {
    TCBMan_2__TKilx(self, var1, 12656, 12703);
}

/* completo: 0 TODO */
void TCBMan_2_Dispose(TCBMan_2 *self, GlobalWork * var1) {
    int8_t var3 = 0;
    {
    bool var10001;
    int32_t var2;
    {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (self->gl = var1->gl);
    if ((self->ChrGameData == NULL)) {
        {
        goto J2C_BRK_2;
        }
    }
    (var2 = 0);
    while (true) {
        {
        {
            J2CExFrame j2c_tf3;
            static const int32_t j2c_tc3[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf3, j2c_tc3, 1);
            if (setjmp(j2c_tf3.jb) == 0) {
                if ((var2 >= J2C_ALEN(self->ChrGameData))) {
                    {
                    J2C_ex_pop(&j2c_tf3);
                    break;
                    }
                }
                if ((self->ChrGameData[var2] != NULL)) {
                    {
                    GameData_Dispose(self->ChrGameData[var2], var1);
                    (self->ChrGameData[var2] = NULL);
                    }
                }
                J2C_ex_pop(&j2c_tf3);
            } else {
                void *j2c_te3 = j2c_tf3.exc;
                if (J2C_ex_is(j2c_te3, J2C_EX_Exception)) {
                    void * var15 = j2c_te3;
                    (void)var15;
                    (var10001 = false);
                    goto J2C_BRK_1;
                }
            }
        }
        (++var2);
        }
    }
    }
    J2C_BRK_2:;
    {
        J2CExFrame j2c_tf4;
        static const int32_t j2c_tc4[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf4, j2c_tc4, 1);
        if (setjmp(j2c_tf4.jb) == 0) {
            if ((self->pGameData != NULL)) {
                {
                GameData_Dispose(self->pGameData, var1);
                (self->pGameData = NULL);
                }
            }
            J2C_ex_pop(&j2c_tf4);
        } else {
            void *j2c_te4 = j2c_tf4.exc;
            if (J2C_ex_is(j2c_te4, J2C_EX_Exception)) {
                void * var14 = j2c_te4;
                (void)var14;
                (var10001 = false);
                goto J2C_BRK_1;
            }
        }
    }
    {
        J2CExFrame j2c_tf5;
        static const int32_t j2c_tc5[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf5, j2c_tc5, 1);
        if (setjmp(j2c_tf5.jb) == 0) {
            if ((self->pTextData != NULL)) {
                {
                GameData_Dispose(self->pTextData, var1);
                (self->pTextData = NULL);
                }
            }
            J2C_ex_pop(&j2c_tf5);
        } else {
            void *j2c_te5 = j2c_tf5.exc;
            if (J2C_ex_is(j2c_te5, J2C_EX_Exception)) {
                void * var13 = j2c_te5;
                (void)var13;
                (var10001 = false);
                goto J2C_BRK_1;
            }
        }
    }
    for ((var2 = 0); (var2 < 31); (++var2)) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (TCBManajer_Create[var2] = (-1));
        (TCBManajer_CreatedAct[var2] = (-1));
        (TCBManajer_LoadFilter[var2] = 0);
        }
    }
    {
    {
        J2CExFrame j2c_tf7;
        static const int32_t j2c_tc7[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf7, j2c_tc7, 1);
        if (setjmp(j2c_tf7.jb) == 0) {
            if ((self->stringTexture == NULL)) {
                {
                goto J2C_BRK_6;
                }
            }
            if ((self->stringTexture[0] != NULL)) {
                {
                StringTexture_Dispose(self->stringTexture[0], var1->gl);
                (self->stringTexture[0] = NULL);
                }
            }
            J2C_ex_pop(&j2c_tf7);
        } else {
            void *j2c_te7 = j2c_tf7.exc;
            if (J2C_ex_is(j2c_te7, J2C_EX_Exception)) {
                void * var11 = j2c_te7;
                (void)var11;
                (var10001 = false);
                goto J2C_BRK_1;
            }
        }
    }
    {
        J2CExFrame j2c_tf8;
        static const int32_t j2c_tc8[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf8, j2c_tc8, 1);
        if (setjmp(j2c_tf8.jb) == 0) {
            if ((self->stringTexture[1] != NULL)) {
                {
                StringTexture_Dispose(self->stringTexture[1], var1->gl);
                (self->stringTexture[1] = NULL);
                }
            }
            J2C_ex_pop(&j2c_tf8);
        } else {
            void *j2c_te8 = j2c_tf8.exc;
            if (J2C_ex_is(j2c_te8, J2C_EX_Exception)) {
                void * var10 = j2c_te8;
                (void)var10;
                (var10001 = false);
                goto J2C_BRK_1;
            }
        }
    }
    }
    J2C_BRK_6:;
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (self->stringTexture = NULL);
    for ((var2 = var3); (var2 < 1170); (++var2)) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (self->TCBList[var2] = NULL);
        }
    }
    {
        J2CExFrame j2c_tf9;
        static const int32_t j2c_tc9[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf9, j2c_tc9, 1);
        if (setjmp(j2c_tf9.jb) == 0) {
            if ((self->loadingImage != NULL)) {
                {
                AndroidGLTexture_Dispose(self->loadingImage, var1->gl);
                (self->loadingImage = NULL);
                }
            }
            J2C_ex_pop(&j2c_tf9);
        } else {
            void *j2c_te9 = j2c_tf9.exc;
            if (J2C_ex_is(j2c_te9, J2C_EX_Exception)) {
                void * var7 = j2c_te9;
                (void)var7;
                (var10001 = false);
                goto J2C_BRK_1;
            }
        }
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (self->SortTable = NULL);
    (self->ObjStock = NULL);
    (self->controller = NULL);
    }
    J2C_BRK_1:;
    {
        J2CExFrame j2c_tf10;
        static const int32_t j2c_tc10[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf10, j2c_tc10, 1);
        if (setjmp(j2c_tf10.jb) == 0) {
            if ((self->osb != NULL)) {
                {
                offscreen_Dispose(self->osb, var1->gl);
                (self->osb = NULL);
                (self->osbOK = true);
                }
            }
            J2C_ex_pop(&j2c_tf10);
        } else {
            void *j2c_te10 = j2c_tf10.exc;
            if (J2C_ex_is(j2c_te10, J2C_EX_Exception)) {
                void * var5 = j2c_te10;
                (void)var5;
            }
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_Draw(TCBMan_2 *self, GlobalWork * var1) {
    if (((!TCBManajer_bDrawSkip) && (!var1->bResume))) {
        {
        (self->gl = var1->gl);
        if ((self->osb != NULL)) {
            {
            offscreen_bind(self->osb, self->gl, var1);
            Graphics2D_clear(Graphics2D_getInstance(), var1->gl);
            {
                J2CExFrame j2c_tf1;
                static const int32_t j2c_tc1[] = { J2C_EX_Exception };
                J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
                if (setjmp(j2c_tf1.jb) == 0) {
                    TCBManajer_DrawExec(self, var1);
                    Graphics2D_flash(Graphics2D_getInstance(), var1->gl);
                    J2C_ex_pop(&j2c_tf1);
                } else {
                    void *j2c_te1 = j2c_tf1.exc;
                    if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                        void * var4 = j2c_te1;
                        (void)var4;
                    }
                }
            }
            offscreen_bindClear(self->osb, self->gl, var1);
            Graphics2D_clear(Graphics2D_getInstance(), var1->gl);
            offscreen_draw(self->osb, self->gl, (var1->iScreenDrawOffsetX - var1->iScreenOffsetX), var1->iScreenDrawOffsetY, var1->iScreenScalWidth, var1->iScreenScalHeight);
            Graphics2D_flash(Graphics2D_getInstance(), var1->gl);
            }
        } else {
            {
            Graphics2D_clear(Graphics2D_getInstance(), var1->gl);
            {
                J2CExFrame j2c_tf2;
                static const int32_t j2c_tc2[] = { J2C_EX_Exception };
                J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                if (setjmp(j2c_tf2.jb) == 0) {
                    TCBManajer_DrawExec(self, var1);
                    Graphics2D_flash(Graphics2D_getInstance(), var1->gl);
                    J2C_ex_pop(&j2c_tf2);
                } else {
                    void *j2c_te2 = j2c_tf2.exc;
                    if (J2C_ex_is(j2c_te2, J2C_EX_Exception)) {
                        void * var3 = j2c_te2;
                        (void)var3;
                    }
                }
            }
            }
        }
        }
    } else {
        {
        Graphics2D_clear(Graphics2D_getInstance(), var1->gl);
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_DrawImage(TCBMan_2 *self, GlobalWork * var1, ObjReq * var2, int32_t var3, int32_t var4, int32_t var5, int32_t var6, int32_t var7, int32_t var8, int32_t var9, int32_t var10, int32_t var11, int32_t var12) {
    (var10 = (var2->img * 9));
    int32_t var20 = (GameData_getData(self->ChrGameData[var2->acttype], 0)[var10] & 255);
    int32_t var17 = GameData_getImageWidth(self->ChrGameData[var2->acttype], var20);
    int32_t var22 = GameData_getImageHeight(self->ChrGameData[var2->acttype], var20);
    if (((var17 > 0) && (var22 > 0))) {
        {
        int16_t var18 = ((int16_t)(((((GameData_getData(self->ChrGameData[var2->acttype], 0)[(var10 + 1)] & 255) & 255) << 8) | ((GameData_getData(self->ChrGameData[var2->acttype], 0)[(var10 + 2)] & 255) & 255))));
        int32_t var19 = var2->iOffsetSprXPos;
        int16_t var21 = ((int16_t)(((((GameData_getData(self->ChrGameData[var2->acttype], 0)[(var10 + 3)] & 255) & 255) << 8) | ((GameData_getData(self->ChrGameData[var2->acttype], 0)[(var10 + 4)] & 255) & 255))));
        int32_t var15 = var2->iOffsetSprYPos;
        int32_t var16 = (((int16_t)(((((GameData_getData(self->ChrGameData[var2->acttype], 0)[(var10 + 5)] & 255) & 255) << 8) | ((GameData_getData(self->ChrGameData[var2->acttype], 0)[(var10 + 6)] & 255) & 255)))) + var2->iOffsetSprXSize);
        int8_t var14 = GameData_getData(self->ChrGameData[var2->acttype], 0)[(var10 + 7)];
        int32_t var23 = (((int16_t)((((GameData_getData(self->ChrGameData[var2->acttype], 0)[(var10 + 8)] & 255) & 255) | (((var14 & 255) & 255) << 8)))) + var2->iOffsetSprYSize);
        float var13;
        if (((var2->acttype != 3) && (var2->acttype != 4))) {
            {
            (var13 = 1.0f);
            }
        } else {
            {
            (var13 = 2.0f);
            }
        }
        int32_t var24 = (var2->iAlpha + var2->iGlobalAlpha);
        (var10 = var24);
        if ((var24 > 255)) {
            {
            (var10 = 255);
            }
        }
        (var24 = var10);
        if ((var10 < 0)) {
            {
            (var24 = 0);
            }
        }
        if ((GameData_getImage(self->ChrGameData[var2->acttype], var20) != 0)) {
            {
            if (((var24 == 0) && ((var2->wActFlag & 2048) == 0))) {
                {
                Graphics2D_drawMode(Graphics2D_getInstance(), var1->gl, 3);
                Graphics2D_setColorGl(Graphics2D_getInstance(), var1->gl, 255, 255, 255, 255);
                }
            } else if ((((var2->wActFlag & 512) == 0) && ((var2->wObjFlag & 512) == 0))) {
                {
                if ((((var2->wActFlag & 1024) == 0) && ((var2->wObjFlag & 1024) == 0))) {
                    {
                    if ((var24 == 255)) {
                        {
                        Graphics2D_drawMode(Graphics2D_getInstance(), var1->gl, 3);
                        }
                    } else {
                        {
                        Graphics2D_drawMode(Graphics2D_getInstance(), var1->gl, 0);
                        }
                    }
                    Graphics2D_setColorGl(Graphics2D_getInstance(), var1->gl, 255, 255, 255, var24);
                    }
                } else {
                    {
                    Graphics2D_setColorGl(Graphics2D_getInstance(), var1->gl, 255, 255, 255, 255);
                    Graphics2D_drawMode(Graphics2D_getInstance(), var1->gl, 2);
                    }
                }
                }
            } else {
                {
                Graphics2D_setColorGl(Graphics2D_getInstance(), var1->gl, 255, 255, 255, var24);
                Graphics2D_drawMode(Graphics2D_getInstance(), var1->gl, 1);
                }
            }
            int8_t var25 = 0;
            if (((var5 & 16) != 0)) {
                {
                (var10 = (var3 - ((var16 * var11) / 100)));
                (var3 = 1);
                }
            } else {
                {
                (var10 = var3);
                (var3 = var25);
                }
            }
            if (((var5 & 32) != 0)) {
                {
                (var4 -= ((var23 * var12) / 100));
                (var3 |= 2);
                }
            }
            Graphics2D_drawTexture__1(Graphics2D_getInstance(), var1->gl, GameData_getImage(self->ChrGameData[var2->acttype], var20), var10, var4, (var8 + var6), (var9 + var7), var16, var23, ((((float)((var18 + var19))) * var13) / ((float)(var17))), ((((float)((var21 + var15))) * var13) / ((float)(var22))), ((((float)(var16)) * var13) / ((float)(var17))), ((((float)(var23)) * var13) / ((float)(var22))), var3, var2->iRotate, (((float)(var11)) / 100.0f), (((float)(var12)) / 100.0f));
            (TCBManajer_bDrawPiece = true);
            }
        }
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_DrawSprite(TCBMan_2 *self, GlobalWork * var1, ObjReq * var2, int32_t var3, int32_t var4, int32_t var5, int32_t var6, int32_t var7) {
    if ((var2->iSpriteStatus[2] > 0)) {
        {
        (var5 = (var2->acttype & (-1044481)));
        int8_t * var13;
        if (((TCBManajer_iBackXSize == 0) && ((var2->wObjFlag & 2) != 0))) {
            {
            (var13 = GameData_getData(self->ChrGameData[var5], 0));
            (var7 = var2->img);
            int8_t var15 = var13[((var7 << 1) + 5)];
            (TCBManajer_iBackXSize = ((var13[((((((int16_t)((((var13[((var7 << 1) + 4)] & 255) & 255) | (((var15 & 255) & 255) << 8)))) << 2) + 4) + (((int16_t)(((((var13[1] & 255) & 255) << 8) | ((var13[0] & 255) & 255)))) << 1)) + 4)] & 255) << 5));
            }
        }
        SpriteData * var14 = GameData_getSprite(self->ChrGameData[var5]);
        if ((var14 != NULL)) {
            {
            int32_t var8;
            {
            (var13 = SpriteData_getData__0(var14));
            (var7 = 0);
            (var6 = 0);
            if (((var2->wObjFlag & 2) != 0)) {
                {
                (var6 = ((var1->iScreenDrawOffsetX - var1->iScreenOffsetX) - 632));
                (var8 = var1->iScreenScalWidth);
                (var5 = var6);
                if ((var2->Work[3] > 0)) {
                    {
                    (var5 = var6);
                    if ((var2->Work[3] != 100)) {
                        {
                        (var5 = (var6 * var2->Work[3]));
                        }
                    }
                    }
                }
                (var6 = var8);
                (var7 = var5);
                if ((var3 > (-300))) {
                    {
                    (var3 -= TCBManajer_iBackXSize);
                    (var6 = var5);
                    (var7 = var8);
                    (var5 = var3);
                    goto J2C_BRK_1;
                    }
                }
                }
            }
            (var5 = var6);
            (var6 = var7);
            (var7 = var5);
            }
            J2C_BRK_1:;
            for ((var5 = var3); (var5 < var1->iScreenScalWidth); (var5 += TCBManajer_iBackXSize)) {
                {
                if ((((var2->wObjFlag & 2) == 0) || ((var5 >= var6) && (var5 <= var7)))) {
                    {
                    (var3 = var2->iSpriteStatus[20]);
                    for ((var8 = 0); (var8 < var2->iSpriteStatus[3]); (++var8)) {
                        {
                        int32_t var9 = (var13[(var3 + 34)] & 255);
                        if ((var9 == 0)) {
                            {
                            (var3 += var2->iSpriteStatus[21]);
                            }
                        } else if ((((int16_t)(((var13[var3] & 255) | ((var13[(var3 + 1)] & 255) << 8)))) < 0)) {
                            {
                            (var3 += var2->iSpriteStatus[21]);
                            }
                        } else {
                            {
                            int32_t var11 = SpriteData_getImage(var14, ((int16_t)(((var13[var3] & 255) | ((var13[(var3 + 1)] & 255) << 8)))));
                            int32_t var12 = SpriteData_getImageWidth(var14, ((int16_t)(((var13[var3] & 255) | ((var13[(var3 + 1)] & 255) << 8)))));
                            int32_t var10 = SpriteData_getImageHeight(var14, ((int16_t)(((var13[var3] & 255) | ((var13[(var3 + 1)] & 255) << 8)))));
                            if ((((var11 != 0) && (var12 > 0)) && (var10 > 0))) {
                                {
                                Graphics2D_setColorGl(Graphics2D_getInstance(), var1->gl, 255, 255, 255, var9);
                                switch ((var13[(var3 + 35)] & 255)) {
                                case 0:
                                    if ((var9 != 255)) {
                                        {
                                        Graphics2D_drawMode(Graphics2D_getInstance(), var1->gl, 0);
                                        }
                                    } else {
                                        {
                                        Graphics2D_drawMode(Graphics2D_getInstance(), var1->gl, 3);
                                        }
                                    }
                                    break;
                                case 1:
                                    Graphics2D_drawMode(Graphics2D_getInstance(), var1->gl, 1);
                                    break;
                                case 2:
                                    Graphics2D_drawMode(Graphics2D_getInstance(), var1->gl, 2);
                                }
                                (TCBManajer___vertex[0] = ((int16_t)(((var13[(var3 + 2)] & 255) | ((var13[((var3 + 2) + 1)] & 255) << 8)))));
                                (TCBManajer___vertex[1] = ((int16_t)(((var13[(var3 + 4)] & 255) | ((var13[((var3 + 4) + 1)] & 255) << 8)))));
                                (TCBManajer___vertex[2] = ((int16_t)(((var13[(var3 + 6)] & 255) | ((var13[((var3 + 6) + 1)] & 255) << 8)))));
                                (TCBManajer___vertex[3] = ((int16_t)(((var13[(var3 + 8)] & 255) | ((var13[((var3 + 8) + 1)] & 255) << 8)))));
                                (TCBManajer___vertex[4] = ((int16_t)(((var13[(var3 + 10)] & 255) | ((var13[((var3 + 10) + 1)] & 255) << 8)))));
                                (TCBManajer___vertex[5] = ((int16_t)(((var13[(var3 + 12)] & 255) | ((var13[((var3 + 12) + 1)] & 255) << 8)))));
                                (TCBManajer___vertex[8] = ((int16_t)(((var13[(var3 + 14)] & 255) | ((var13[((var3 + 14) + 1)] & 255) << 8)))));
                                (TCBManajer___vertex[9] = ((int16_t)(((var13[(var3 + 16)] & 255) | ((var13[((var3 + 16) + 1)] & 255) << 8)))));
                                (TCBManajer___coord[0] = (((float)(((int16_t)(((var13[(var3 + 18)] & 255) | ((var13[((var3 + 18) + 1)] & 255) << 8)))))) / ((float)(var12))));
                                (TCBManajer___coord[1] = (((float)(((int16_t)(((var13[(var3 + 20)] & 255) | ((var13[((var3 + 20) + 1)] & 255) << 8)))))) / ((float)(var10))));
                                (TCBManajer___coord[2] = (((float)(((int16_t)(((var13[(var3 + 22)] & 255) | ((var13[((var3 + 22) + 1)] & 255) << 8)))))) / ((float)(var12))));
                                (TCBManajer___coord[3] = (((float)(((int16_t)(((var13[(var3 + 24)] & 255) | ((var13[((var3 + 24) + 1)] & 255) << 8)))))) / ((float)(var10))));
                                (TCBManajer___coord[4] = (((float)(((int16_t)(((var13[(var3 + 26)] & 255) | ((var13[((var3 + 26) + 1)] & 255) << 8)))))) / ((float)(var12))));
                                (TCBManajer___coord[5] = (((float)(((int16_t)(((var13[(var3 + 28)] & 255) | ((var13[((var3 + 28) + 1)] & 255) << 8)))))) / ((float)(var10))));
                                (TCBManajer___coord[6] = TCBManajer___coord[0]);
                                (TCBManajer___coord[7] = TCBManajer___coord[1]);
                                (TCBManajer___coord[8] = (((float)(((int16_t)(((var13[(var3 + 30)] & 255) | ((var13[((var3 + 30) + 1)] & 255) << 8)))))) / ((float)(var12))));
                                (TCBManajer___coord[9] = (((float)(((int16_t)(((var13[(var3 + 32)] & 255) | ((var13[((var3 + 32) + 1)] & 255) << 8)))))) / ((float)(var10))));
                                (TCBManajer___coord[10] = TCBManajer___coord[4]);
                                (TCBManajer___coord[11] = TCBManajer___coord[5]);
                                (TCBManajer___vertex[0] += var5);
                                (TCBManajer___vertex[1] = (-(TCBManajer___vertex[1] + var4)));
                                (TCBManajer___vertex[2] += var5);
                                (TCBManajer___vertex[3] = (-(TCBManajer___vertex[3] + var4)));
                                (TCBManajer___vertex[4] += var5);
                                (TCBManajer___vertex[5] = (-(TCBManajer___vertex[5] + var4)));
                                (TCBManajer___vertex[8] += var5);
                                (TCBManajer___vertex[9] = (-(TCBManajer___vertex[9] + var4)));
                                Graphics2D_drawTexture__2(Graphics2D_getInstance(), var1->gl, var11, TCBManajer___vertex, TCBManajer___coord);
                                (var3 += var2->iSpriteStatus[21]);
                                }
                            } else {
                                {
                                (var3 += var2->iSpriteStatus[21]);
                                }
                            }
                            }
                        }
                        }
                    }
                    if (((var2->wObjFlag & 2) == 0)) {
                        {
                        break;
                        }
                    }
                    }
                }
                }
            }
            }
        }
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_DrawText(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4, const char * var5, int32_t var6, int32_t var7, int32_t var8, int32_t var9, int32_t var10, int32_t var11, int32_t var12) {
    RectF * var14 = StringTexture_drawString(self->stringTexture[var2], var5, var8, var9, var10, var11, 255);
    if ((var14 != NULL)) {
        {
        (TCBManajer_iStringXpos = (((int32_t)(var14->left)) + ((int32_t)(RectF_width(var14)))));
        TCB * var13 = TCBMan_2__TaskMake(self, var1, 34, var3);
        (var13->_work[0] = var4);
        (var13->_work[1] = var6);
        (var13->_work[2] = var7);
        (var13->_work[3] = ((int32_t)(var14->left)));
        (var13->_work[4] = ((int32_t)(var14->top)));
        (var13->_work[5] = ((int32_t)(RectF_width(var14))));
        (var13->_work[6] = ((int32_t)(RectF_height(var14))));
        (var13->_work[7] = var12);
        (var13->_work[8] = var2);
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_DrawTextClear(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    StringTexture_clear(self->stringTexture[var2]);
}

/* completo: 0 TODO */
int32_t TCBMan_2_EventDamage(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4) {
    (var4 = ((((TCBManajer_AttackMul[var3] * ((int16_t)((((self->ChrGameData[(var3 + 3)]->piGameData[((self->ChrGameData[(var3 + 3)]->piGameDataPos[35] + ((var2 << 1) * self->ChrGameData[(var3 + 3)]->piGameDataXSize[35])) + 1)] << 8) & 0xff00) | self->ChrGameData[(var3 + 3)]->piGameData[(self->ChrGameData[(var3 + 3)]->piGameDataPos[35] + ((var2 << 1) * self->ChrGameData[(var3 + 3)]->piGameDataXSize[35]))])))) / 100) * (100 - TCBManajer_DeffenceMul[var4])) / 100));
    (var2 = var4);
    if (TCBManajer_AngryOn[var3]) {
        {
        int16_t * var5 = self->ChrGameData[(var3 + 3)]->piGameData;
        (var2 = self->ChrGameData[(var3 + 3)]->piGameDataPos[37]);
        (var3 = self->ChrGameData[(var3 + 3)]->piGameDataXSize[37]);
        (var2 = ((var4 * var5[(var2 + 0)]) / 100));
        }
    }
    return var2;
}

/* completo: 0 TODO */
bool TCBMan_2_ExtremeCheck(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    bool var5 = true;
    bool var4;
    if ((var2 == 0)) {
        {
        if ((TCBManajer_Synchro[var3] >= 100)) {
            {
            (var4 = var5);
            if ((TCBManajer_tcbPlayer[var3]->obj->ano == 1)) {
                {
                return var4;
                }
            }
            (var4 = var5);
            if ((TCBManajer_tcbPlayer[var3]->obj->ano == 2)) {
                {
                return var4;
                }
            }
            (var4 = var5);
            if ((TCBManajer_tcbPlayer[var3]->obj->ano == 3)) {
                {
                return var4;
                }
            }
            (var4 = var5);
            if ((TCBManajer_tcbPlayer[var3]->obj->ano == 5)) {
                {
                return var4;
                }
            }
            (var4 = var5);
            if ((TCBManajer_tcbPlayer[var3]->obj->ano == 6)) {
                {
                return var4;
                }
            }
            (var4 = var5);
            if ((TCBManajer_tcbPlayer[var3]->obj->ano == 7)) {
                {
                return var4;
                }
            }
            (var4 = var5);
            if ((TCBManajer_tcbPlayer[var3]->obj->ano == 8)) {
                {
                return var4;
                }
            }
            (var4 = var5);
            if ((TCBManajer_tcbPlayer[var3]->obj->ano == 9)) {
                {
                return var4;
                }
            }
            (var4 = var5);
            if ((TCBManajer_tcbPlayer[var3]->obj->ano == 10)) {
                {
                return var4;
                }
            }
            (var4 = var5);
            if ((TCBManajer_tcbPlayer[var3]->obj->ano == 11)) {
                {
                return var4;
                }
            }
            (var4 = var5);
            if ((TCBManajer_tcbPlayer[var3]->obj->ano == 12)) {
                {
                return var4;
                }
            }
            if ((TCBManajer_tcbPlayer[var3]->obj->ano == 0)) {
                {
                (var4 = var5);
                return var4;
                }
            }
            }
        }
        }
    } else if ((TCBManajer_Synchro[var3] >= 200)) {
        {
        (var4 = var5);
        if ((TCBManajer_tcbPlayer[var3]->obj->ano == 1)) {
            {
            return var4;
            }
        }
        (var4 = var5);
        if ((TCBManajer_tcbPlayer[var3]->obj->ano == 2)) {
            {
            return var4;
            }
        }
        (var4 = var5);
        if ((TCBManajer_tcbPlayer[var3]->obj->ano == 3)) {
            {
            return var4;
            }
        }
        (var4 = var5);
        if ((TCBManajer_tcbPlayer[var3]->obj->ano == 5)) {
            {
            return var4;
            }
        }
        (var4 = var5);
        if ((TCBManajer_tcbPlayer[var3]->obj->ano == 6)) {
            {
            return var4;
            }
        }
        (var4 = var5);
        if ((TCBManajer_tcbPlayer[var3]->obj->ano == 7)) {
            {
            return var4;
            }
        }
        (var4 = var5);
        if ((TCBManajer_tcbPlayer[var3]->obj->ano == 8)) {
            {
            return var4;
            }
        }
        (var4 = var5);
        if ((TCBManajer_tcbPlayer[var3]->obj->ano == 9)) {
            {
            return var4;
            }
        }
        (var4 = var5);
        if ((TCBManajer_tcbPlayer[var3]->obj->ano == 10)) {
            {
            return var4;
            }
        }
        (var4 = var5);
        if ((TCBManajer_tcbPlayer[var3]->obj->ano == 11)) {
            {
            return var4;
            }
        }
        (var4 = var5);
        if ((TCBManajer_tcbPlayer[var3]->obj->ano == 12)) {
            {
            return var4;
            }
        }
        (var4 = var5);
        if ((TCBManajer_tcbPlayer[var3]->obj->ano == 0)) {
            {
            return var4;
            }
        }
        }
    }
    (var4 = false);
    return var4;
}

/* completo: 0 TODO */
bool TCBMan_2_FILEInit(TCBMan_2 *self, GlobalWork * var1) {
    TCBMan_2__FILELoad(self, var1);
    return true;
}

/* completo: 0 TODO */
void TCBMan_2_GDTString(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4, int32_t var5, int32_t var6, int32_t var7, int32_t var8, int32_t var9) {
    TCBMan_2_SetString(self, var1, 0, 0, var2, 0, var3, var4, var5, var6, var7, var8, var9, 0);
}

/* completo: 0 TODO */
void TCBMan_2_Game13(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
}

/* completo: 0 TODO */
void TCBMan_2_GdtBGM(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int32_t var3 = (self->pGameData->piGameData[(self->pGameData->piGameDataPos[161] + (self->pGameData->piGameDataXSize[161] * var2))] - 1);
    if ((TCBManajer_iPlayBGMNo != var3)) {
        {
        if ((self->pGameData->piGameData[((self->pGameData->piGameDataPos[161] + (self->pGameData->piGameDataXSize[161] * var2)) + 1)] == 0)) {
            {
            (TCBManajer_iPlayBGMNo = var3);
            (TCBManajer_bBGMPlayLoop = false);
            TCBManajer_PlayBGM(self, var1, TCBManajer_iPlayBGMNo, TCBManajer_bBGMPlayLoop);
            }
        } else {
            {
            (TCBManajer_iPlayBGMNo = var3);
            (TCBManajer_bBGMPlayLoop = true);
            TCBManajer_PlayBGM(self, var1, TCBManajer_iPlayBGMNo, TCBManajer_bBGMPlayLoop);
            }
        }
        }
    }
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetAppFree(TCBMan_2 *self, GlobalWork * var1) {
    return TCBManajer_ConfigData[12534];
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetAtanTable(TCBMan_2 *self, int32_t var1, int32_t var2) {
    int8_t var5 = 0;
    if ((var1 == 0)) {
        {
        if ((var2 > 0)) {
            {
            (var2 = 128);
            }
        } else {
            {
            (var2 = 384);
            }
        }
        }
    } else if ((var2 == 0)) {
        {
        (var2 = var5);
        if ((var1 <= 0)) {
            {
            (var2 = 256);
            }
        }
        }
    } else {
        {
        float var3;
        float var4;
        if ((var1 > 0)) {
            {
            (var3 = ((float)((var1 >> 16))));
            (var4 = ((float)((var2 >> 16))));
            if ((var2 < 0)) {
                {
                (var4 = (-var4));
                if ((var4 <= var3)) {
                    {
                    (var2 = ((512 - self->AtanTable[((int32_t)(((var4 * 512.0f) / var3)))]) & 511));
                    }
                } else {
                    {
                    int16_t var8;
                    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                    (var8 = self->AtanTable[((int32_t)(((var3 * 512.0f) / var4)))]);
                    (var2 = (var8 + 384));
                    }
                }
                }
            } else if ((var4 > var3)) {
                {
                (var2 = (128 - self->AtanTable[((int32_t)(((var3 * 512.0f) / var4)))]));
                }
            } else {
                {
                (var2 = self->AtanTable[((int32_t)(((var4 * 512.0f) / var3)))]);
                }
            }
            }
        } else {
            {
            (var4 = ((float)((var2 >> 16))));
            (var3 = (-((float)((var1 >> 16)))));
            if ((var2 <= 0)) {
                {
                (var4 = (-var4));
                if ((var4 > var3)) {
                    {
                    (var2 = (384 - self->AtanTable[((int32_t)(((var3 * 512.0f) / var4)))]));
                    }
                } else {
                    {
                    (var2 = (self->AtanTable[((int32_t)(((var4 * 512.0f) / var3)))] + 256));
                    }
                }
                }
            } else if ((var4 > var3)) {
                {
                (var2 = (self->AtanTable[((int32_t)(((var3 * 512.0f) / var4)))] + 128));
                }
            } else {
                {
                (var2 = (256 - self->AtanTable[((int32_t)(((var4 * 512.0f) / var3)))]));
                }
            }
            }
        }
        }
    }
    return var2;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetAttack(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int8_t var4 = 98;
    int32_t var3 = (TCBManajer_Level[var2] + TCBManajer_AddLevel[var2]);
    int16_t * var7 = self->ChrGameData[(var2 + 3)]->piGameData;
    int32_t var5 = self->ChrGameData[(var2 + 3)]->piGameDataPos[3];
    int32_t var6 = self->ChrGameData[(var2 + 3)]->piGameDataXSize[3];
    (var5 = var7[((var5 + 0) + 12)]);
    if ((var3 >= 98)) {
        {
        (var3 = var4);
        }
    }
    for (int32_t var8 = 0; (var8 <= var3); (++var8)) {
        {
        (var5 += self->ChrGameData[(var2 + 3)]->piGameData[((self->ChrGameData[(var2 + 3)]->piGameDataPos[7] + (self->ChrGameData[(var2 + 3)]->piGameDataXSize[7] * var8)) + 1)]);
        }
    }
    return var5;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetAttackEvent(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int8_t var6 = 98;
    int32_t var5 = (TCBManajer_Level[var2] + TCBManajer_AddLevel[var2]);
    int16_t * var8 = self->ChrGameData[(var2 + 3)]->piGameData;
    int32_t var4 = self->ChrGameData[(var2 + 3)]->piGameDataPos[3];
    int32_t var3 = self->ChrGameData[(var2 + 3)]->piGameDataXSize[3];
    (var4 = (var8[((var4 + 0) + 12)] * 10));
    (var8 = self->ChrGameData[(var2 + 3)]->piGameData);
    (var3 = self->ChrGameData[(var2 + 3)]->piGameDataPos[3]);
    int32_t var7 = self->ChrGameData[(var2 + 3)]->piGameDataXSize[3];
    (var3 = (var8[((var3 + 0) + 14)] * 10));
    if ((var3 <= 0)) {
        {
        (var3 = 1000);
        }
    }
    if ((var4 <= 0)) {
        {
        (var4 = 1000);
        }
    }
    if ((var5 >= 98)) {
        {
        (var5 = var6);
        }
    }
    (var7 = 0);
    for (int32_t var9 = 0; (var9 <= var5); (++var9)) {
        {
        (var7 += self->ChrGameData[(var2 + 3)]->piGameData[((self->ChrGameData[(var2 + 3)]->piGameDataPos[7] + (self->ChrGameData[(var2 + 3)]->piGameDataXSize[7] * var9)) + 1)]);
        }
    }
    (var4 = ((var3 + var4) + (var7 * 1000)));
    (var3 = var4);
    if (TCBManajer_AngryOn[var2]) {
        {
        (var8 = self->ChrGameData[(var2 + 3)]->piGameData);
        (var3 = self->ChrGameData[(var2 + 3)]->piGameDataPos[37]);
        (var2 = self->ChrGameData[(var2 + 3)]->piGameDataXSize[37]);
        (var3 = ((var4 * var8[(var3 + 0)]) / 100));
        }
    }
    return var3;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetAttackSelect(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int32_t var4 = (TCBManajer_Level[var2] + TCBManajer_AddLevel[var2]);
    int16_t * var6 = self->ChrGameData[(var2 + 3)]->piGameData;
    int32_t var3 = self->ChrGameData[(var2 + 3)]->piGameDataPos[3];
    int32_t var5 = self->ChrGameData[(var2 + 3)]->piGameDataXSize[3];
    int16_t var7 = var6[((var3 + 0) + 12)];
    (var3 = var4);
    if ((var4 >= 98)) {
        {
        (var3 = 98);
        }
    }
    (var4 = 0);
    for ((var5 = (var7 * 10)); (var4 <= var3); (++var4)) {
        {
        (var5 += (self->ChrGameData[(var2 + 3)]->piGameData[((self->ChrGameData[(var2 + 3)]->piGameDataPos[7] + (self->ChrGameData[(var2 + 3)]->piGameDataXSize[7] * var4)) + 1)] * 1000));
        }
    }
    return var5;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetBOSS(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int8_t var5 = 0;
    int32_t var3 = 0;
    int32_t var4;
    while (true) {
        {
        (var4 = var5);
        if ((var3 >= self->ChrGameData[(var2 + 3)]->piGameDataXSize[40])) {
            {
            break;
            }
        }
        (var4 = (self->ChrGameData[(var2 + 3)]->piGameData[((self->ChrGameData[(var2 + 3)]->piGameDataPos[40] + self->ChrGameData[(var2 + 3)]->piGameDataXSize[40]) + var3)] - 1));
        if (((TCBManajer_ConfigData[(((var4 * 100) + 30) + 1)] != 0) && TCBMan_2_CheckCharctorFiles(self, var1, var4))) {
            {
            break;
            }
        }
        (++var3);
        }
    }
    return var4;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetBall(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    (var2 = ((var2 << 1) + 12445));
    int8_t var3 = TCBManajer_ConfigData[var2];
    return (((TCBManajer_ConfigData[(var2 + 1)] & 255) << 8) | (var3 & 255));
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetBallLine(TCBMan_2 *self, GlobalWork * var1) {
    return ((TCBManajer_ConfigData[12443] & 255) | ((TCBManajer_ConfigData[12444] & 255) << 8));
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetBuyPack(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int8_t var3 = 1;
    int8_t var4;
    if (((var2 >= 0) && ((TCBManajer_ConfigData[((var2 / 8) + 12535)] & (1 << (var2 % 8))) != 0))) {
        {
        (var4 = var3);
        }
    } else {
        {
        (var4 = 0);
        }
    }
    return var4;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetCPU(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int32_t var3;
    if ((TCBMan_2_isMission(self, var1) == 0)) {
        {
        (TCBManajer_iStageMax = 8);
        (var3 = (self->ChrGameData[(var2 + 3)]->piGameData[((self->ChrGameData[(var2 + 3)]->piGameDataPos[40] + (self->ChrGameData[(var2 + 3)]->piGameDataXSize[40] * 3)) + TCBManajer_iStage)] - 1));
        (++TCBManajer_iStageCPU);
        if (TCBMan_2_CheckCharctorFiles(self, var1, var3)) {
            {
            (var2 = var3);
            return var2;
            }
        }
        }
    }
    (var3 = TCBManajer_iStageCPU);
    int32_t var4 = TCBMan_2_GetBOSS(self, var1, var2);
    while (true) {
        {
        if ((var3 >= self->ChrGameData[(var2 + 3)]->piGameDataXSize[40])) {
            {
            (var2 = (-1));
            break;
            }
        }
        int16_t * var7 = self->ChrGameData[(var2 + 3)]->piGameData;
        int32_t var5 = self->ChrGameData[(var2 + 3)]->piGameDataPos[40];
        int32_t var6 = self->ChrGameData[(var2 + 3)]->piGameDataXSize[40];
        int16_t var8 = var7[((var5 + 0) + TCBManajer_iStageCPU)];
        (++TCBManajer_iStageCPU);
        if ((((TCBManajer_iDifficulty == 0) && (TCBManajer_iStage == 6)) || (var8 == 0))) {
            {
            (TCBManajer_iStageMax = TCBManajer_iStage);
            (var2 = var4);
            break;
            }
        }
        (var5 = (var8 - 1));
        if ((((TCBManajer_ConfigData[(((var5 * 100) + 30) + 1)] != 0) && TCBMan_2_CheckCharctorFiles(self, var1, var5)) && (var4 != var5))) {
            {
            (var2 = var5);
            break;
            }
        }
        (++var3);
        }
    }
    return var2;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetCardAddAtack(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int8_t var5 = 0;
    int32_t var4;
    if (((TCBMan_2_isMission(self, var1) == 0) && (TCBManajer_iPlayMode != 8))) {
        {
        (var4 = var5);
        }
    } else {
        {
        int16_t * var9 = self->ChrGameData[(var2 + 3)]->piGameData;
        (var4 = self->ChrGameData[(var2 + 3)]->piGameDataPos[3]);
        int32_t var3 = self->ChrGameData[(var2 + 3)]->piGameDataXSize[3];
        int16_t var7 = var9[((var4 + 0) + 9)];
        (var9 = self->pGameData->piGameData);
        (var4 = self->pGameData->piGameDataPos[155]);
        (var3 = self->pGameData->piGameDataXSize[155]);
        int16_t var8 = var9[(var4 + 0)];
        (var4 = 0);
        for ((var3 = 0); (var4 < TCBManajer_PlayerCardCount[var2]); (++var4)) {
            {
            int32_t var6 = ((var3 + ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var4] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var4] + 170)] * 50)) + (TCBManajer_PlayerCardLevel[var2][var4] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var4] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var4] + 170)] * 50)) + (TCBManajer_PlayerCardLevel[var2][var4] << 1))] & 255))))) + (((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var4] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var4] + 170)] * 6)) + (TCBManajer_PlayerCardLevel[var2][var4] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var4] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var4] + 170)] * 6)) + (TCBManajer_PlayerCardLevel[var2][var4] << 1))] & 255)))) * 1000));
            (var3 = var6);
            if ((var7 == ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var4] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var4] + 170)] * 44)) + (TCBManajer_PlayerCardLevel[var2][var4] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var4] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var4] + 170)] * 44)) + (TCBManajer_PlayerCardLevel[var2][var4] << 1))] & 255)))))) {
                {
                (var3 = (var6 + var8));
                }
            }
            }
        }
        for ((var4 = 0); (var4 < TCBManajer_PlayerCardFormationCount[var2]); (++var4)) {
            {
            (var3 += TCBMan_2_GetCardAttackFm(self, var1, var2, var4));
            }
        }
        (var2 = (self->pGameData->piGameDataYSize[149] - 1));
        while (true) {
            {
            (var4 = var5);
            if ((var2 < 0)) {
                {
                break;
                }
            }
            if ((var3 >= (self->pGameData->piGameData[(self->pGameData->piGameDataPos[149] + (self->pGameData->piGameDataXSize[149] * var2))] * 1000))) {
                {
                (var4 = var2);
                break;
                }
            }
            (--var2);
            }
        }
        }
    }
    return var4;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetCardAngry(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int8_t var7 = 0;
    int32_t var6 = 0;
    int32_t var3 = 0;
    while (true) {
        {
        int32_t var4 = var7;
        int32_t var5 = var3;
        if ((var6 >= TCBManajer_PlayerCardCount[var2])) {
            {
            while ((var4 < TCBManajer_PlayerCardFormationCount[var2])) {
                {
                int16_t var9 = self->pGameData->piGameData[(self->pGameData->piGameDataPos[50] + (TCBManajer_PlayerCardFormation[var2][var4] * self->pGameData->piGameDataXSize[50]))];
                int16_t * var8 = self->pGameData->piGameData;
                (var3 = self->pGameData->piGameDataPos[var9]);
                (var5 += var8[((self->pGameData->piGameDataXSize[var9] << 4) + var3)]);
                (++var4);
                }
            }
            return var5;
            }
        }
        (var3 += ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var6] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var6] + 170)] << 5)) + (TCBManajer_PlayerCardLevel[var2][var6] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var6] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var6] + 170)] << 5)) + (TCBManajer_PlayerCardLevel[var2][var6] << 1))] & 255)))));
        (++var6);
        }
    }
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetCardAttack(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int8_t var8 = 0;
    int16_t * var11 = self->ChrGameData[(var2 + 3)]->piGameData;
    int32_t var3 = self->ChrGameData[(var2 + 3)]->piGameDataPos[3];
    int32_t var4 = self->ChrGameData[(var2 + 3)]->piGameDataXSize[3];
    int16_t var9 = var11[((var3 + 0) + 9)];
    (var11 = self->pGameData->piGameData);
    (var3 = self->pGameData->piGameDataPos[155]);
    (var4 = self->pGameData->piGameDataXSize[155]);
    int16_t var10 = var11[(var3 + 0)];
    int32_t var5 = 0;
    (var4 = 0);
    (var3 = 0);
    while (true) {
        {
        int32_t var6 = var8;
        int32_t var7 = var3;
        if ((var5 >= TCBManajer_PlayerCardCount[var2])) {
            {
            while ((var6 < TCBManajer_PlayerCardFormationCount[var2])) {
                {
                int16_t var12 = self->pGameData->piGameData[(self->pGameData->piGameDataPos[50] + (TCBManajer_PlayerCardFormation[var2][var6] * self->pGameData->piGameDataXSize[50]))];
                (var11 = self->pGameData->piGameData);
                (var5 = self->pGameData->piGameDataPos[var12]);
                (var7 += var11[((self->pGameData->piGameDataXSize[var12] * 3) + var5)]);
                (++var6);
                }
            }
            (var3 = ((var4 / 1000) + var7));
            (var2 = var3);
            if ((var3 == 0)) {
                {
                (var2 = 1);
                }
            }
            return var2;
            }
        }
        (var4 += ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var5] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var5] + 170)] * 50)) + (TCBManajer_PlayerCardLevel[var2][var5] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var5] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var5] + 170)] * 50)) + (TCBManajer_PlayerCardLevel[var2][var5] << 1))] & 255)))));
        (var6 = (var3 + ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var5] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var5] + 170)] * 6)) + (TCBManajer_PlayerCardLevel[var2][var5] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var5] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var5] + 170)] * 6)) + (TCBManajer_PlayerCardLevel[var2][var5] << 1))] & 255))))));
        (var3 = var4);
        if ((var9 == ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var5] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var5] + 170)] * 44)) + (TCBManajer_PlayerCardLevel[var2][var5] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var5] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var5] + 170)] * 44)) + (TCBManajer_PlayerCardLevel[var2][var5] << 1))] & 255)))))) {
            {
            (var3 = (var4 + var10));
            }
        }
        (++var5);
        (var4 = var3);
        (var3 = var6);
        }
    }
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetCardAttackFm(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    if (((TCBManajer_PlayerCardFormationCount[var2] > var3) && (TCBManajer_PlayerCardFormation[var2][var3] != 0))) {
        {
        int16_t var5 = self->pGameData->piGameData[(self->pGameData->piGameDataPos[50] + (TCBManajer_PlayerCardFormation[var2][var3] * self->pGameData->piGameDataXSize[50]))];
        int16_t * var4 = self->pGameData->piGameData;
        (var2 = self->pGameData->piGameDataPos[var5]);
        (var2 = (var4[((self->pGameData->piGameDataXSize[var5] * 3) + var2)] * 1000));
        }
    } else {
        {
        (var2 = 0);
        }
    }
    return var2;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetCardAttackFmALL(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int32_t var4 = 0;
    for (int32_t var3 = 0; (var3 < TCBManajer_PlayerCardFormationCount[var2]); (++var3)) {
        {
        int16_t var5 = self->pGameData->piGameData[(self->pGameData->piGameDataPos[50] + (TCBManajer_PlayerCardFormation[var2][var3] * self->pGameData->piGameDataXSize[50]))];
        int16_t * var7 = self->pGameData->piGameData;
        int32_t var6 = self->pGameData->piGameDataPos[var5];
        (var4 += (var7[((self->pGameData->piGameDataXSize[var5] * 3) + var6)] * 1000));
        }
    }
    return var4;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetCardBattlePoint(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    int16_t * var10 = self->ChrGameData[(var2 + 3)]->piGameData;
    int32_t var4 = self->ChrGameData[(var2 + 3)]->piGameDataPos[3];
    int32_t var5 = self->ChrGameData[(var2 + 3)]->piGameDataXSize[3];
    int16_t var6 = var10[((var4 + 0) + 9)];
    (var10 = self->pGameData->piGameData);
    (var5 = self->pGameData->piGameDataPos[155]);
    (var4 = self->pGameData->piGameDataXSize[155]);
    int16_t var9 = var10[(var5 + 0)];
    if ((TCBManajer_PlayerCardCount[var2] <= var3)) {
        {
        (var2 = 0);
        }
    } else {
        {
        (var5 = ((((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var3] + 170)] * 50)) + (TCBManajer_PlayerCardLevel[var2][var3] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var3] + 170)] * 50)) + (TCBManajer_PlayerCardLevel[var2][var3] << 1))] & 255)))) + 0) + ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var3] + 170)] * 52)) + (TCBManajer_PlayerCardLevel[var2][var3] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var3] + 170)] * 52)) + (TCBManajer_PlayerCardLevel[var2][var3] << 1))] & 255))))));
        int16_t var7 = ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var3] + 170)] * 6)) + (TCBManajer_PlayerCardLevel[var2][var3] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var3] + 170)] * 6)) + (TCBManajer_PlayerCardLevel[var2][var3] << 1))] & 255))));
        int16_t var8 = ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var3] + 170)] * 12)) + (TCBManajer_PlayerCardLevel[var2][var3] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var3] + 170)] * 12)) + (TCBManajer_PlayerCardLevel[var2][var3] << 1))] & 255))));
        (var4 = var5);
        if ((var6 == ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var3] + 170)] * 44)) + (TCBManajer_PlayerCardLevel[var2][var3] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var3] + 170)] * 44)) + (TCBManajer_PlayerCardLevel[var2][var3] << 1))] & 255)))))) {
            {
            (var4 = (var5 + (var9 << 1)));
            }
        }
        (var3 = (var4 + (((var7 + 0) + var8) * 1000)));
        (var2 = var3);
        if ((var3 < 1000)) {
            {
            (var2 = 1000);
            }
        }
        }
    }
    return var2;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetCardBattlePointFm(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    return (TCBMan_2_GetCardAttackFm(self, var1, var2, var3) + TCBMan_2_GetCardDefenceFm(self, var1, var2, var3));
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetCardDefenceFm(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    if (((TCBManajer_PlayerCardFormationCount[var2] > var3) && (TCBManajer_PlayerCardFormation[var2][var3] != 0))) {
        {
        int16_t var5 = self->pGameData->piGameData[(self->pGameData->piGameDataPos[50] + (TCBManajer_PlayerCardFormation[var2][var3] * self->pGameData->piGameDataXSize[50]))];
        int16_t * var4 = self->pGameData->piGameData;
        (var3 = self->pGameData->piGameDataPos[var5]);
        (var2 = (var4[((self->pGameData->piGameDataXSize[var5] * 6) + var3)] * 1000));
        }
    } else {
        {
        (var2 = 0);
        }
    }
    return var2;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetCardDefenceFmALL(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int32_t var4 = 0;
    for (int32_t var3 = 0; (var3 < TCBManajer_PlayerCardFormationCount[var2]); (++var3)) {
        {
        int16_t var5 = self->pGameData->piGameData[(self->pGameData->piGameDataPos[50] + (TCBManajer_PlayerCardFormation[var2][var3] * self->pGameData->piGameDataXSize[50]))];
        int16_t * var7 = self->pGameData->piGameData;
        int32_t var6 = self->pGameData->piGameDataPos[var5];
        (var4 += (var7[((self->pGameData->piGameDataXSize[var5] * 6) + var6)] * 1000));
        }
    }
    return var4;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetCardDeffence(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int8_t var8 = 0;
    int16_t * var11 = self->ChrGameData[(var2 + 3)]->piGameData;
    int32_t var4 = self->ChrGameData[(var2 + 3)]->piGameDataPos[3];
    int32_t var3 = self->ChrGameData[(var2 + 3)]->piGameDataXSize[3];
    int16_t var9 = var11[((var4 + 0) + 9)];
    (var11 = self->pGameData->piGameData);
    (var3 = self->pGameData->piGameDataPos[155]);
    (var4 = self->pGameData->piGameDataXSize[155]);
    int16_t var10 = var11[(var3 + 0)];
    int32_t var5 = 0;
    (var4 = 0);
    (var3 = 0);
    while (true) {
        {
        int32_t var6 = var8;
        int32_t var7 = var3;
        if ((var5 >= TCBManajer_PlayerCardCount[var2])) {
            {
            while ((var6 < TCBManajer_PlayerCardFormationCount[var2])) {
                {
                int16_t var12 = self->pGameData->piGameData[(self->pGameData->piGameDataPos[50] + (TCBManajer_PlayerCardFormation[var2][var6] * self->pGameData->piGameDataXSize[50]))];
                (var11 = self->pGameData->piGameData);
                (var3 = self->pGameData->piGameDataPos[var12]);
                (var7 += var11[((self->pGameData->piGameDataXSize[var12] * 6) + var3)]);
                (++var6);
                }
            }
            (var3 = ((var4 / 1000) + var7));
            (var2 = var3);
            if ((var3 == 0)) {
                {
                (var2 = 1);
                }
            }
            return var2;
            }
        }
        (var4 += ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var5] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var5] + 170)] * 52)) + (TCBManajer_PlayerCardLevel[var2][var5] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var5] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var5] + 170)] * 52)) + (TCBManajer_PlayerCardLevel[var2][var5] << 1))] & 255)))));
        (var6 = (var3 + ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var5] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var5] + 170)] * 12)) + (TCBManajer_PlayerCardLevel[var2][var5] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var5] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var5] + 170)] * 12)) + (TCBManajer_PlayerCardLevel[var2][var5] << 1))] & 255))))));
        (var3 = var4);
        if ((var9 == ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var5] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var5] + 170)] * 44)) + (TCBManajer_PlayerCardLevel[var2][var5] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var5] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var5] + 170)] * 44)) + (TCBManajer_PlayerCardLevel[var2][var5] << 1))] & 255)))))) {
            {
            (var3 = (var4 + var10));
            }
        }
        (++var5);
        (var4 = var3);
        (var3 = var6);
        }
    }
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetCardIndexFm(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4) {
    int16_t var5;
    if (((TCBManajer_PlayerCardFormationCount[var2] > var3) && (TCBManajer_PlayerCardFormation[var2][var3] != 0))) {
        {
        (var5 = self->pGameData->piGameData[(((self->pGameData->piGameDataPos[50] + (TCBManajer_PlayerCardFormation[var2][var3] * self->pGameData->piGameDataXSize[50])) + 5) + var4)]);
        }
    } else {
        {
        (var5 = 0);
        }
    }
    return var5;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetCardLevel(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int8_t var3 = 11;
    (var2 = (TCBManajer_ConfigData[(var2 + 11000)] - 1));
    if ((var2 > 11)) {
        {
        (var2 = var3);
        }
    }
    return var2;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetCardNo(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    (var3 = ((((var2 * 100) + 30) + 22) + (var3 << 1)));
    int8_t var4 = TCBManajer_ConfigData[var3];
    return (((TCBManajer_ConfigData[(var3 + 1)] & 255) << 8) | (var4 & 255));
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetCardRushRed(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int8_t var5 = 0;
    int32_t var4 = 0;
    int32_t var3;
    for ((var3 = 0); (var4 < TCBManajer_PlayerCardCount[var2]); (++var4)) {
        {
        (var3 += ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var4] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var4] + 170)] * 40)) + (TCBManajer_PlayerCardLevel[var2][var4] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var4] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var4] + 170)] * 40)) + (TCBManajer_PlayerCardLevel[var2][var4] << 1))] & 255)))));
        }
    }
    for ((var4 = 0); (var4 < TCBManajer_PlayerCardFormationCount[var2]); (++var4)) {
        {
        int16_t var7 = self->pGameData->piGameData[(self->pGameData->piGameDataPos[50] + (TCBManajer_PlayerCardFormation[var2][var4] * self->pGameData->piGameDataXSize[50]))];
        int16_t * var8 = self->pGameData->piGameData;
        int32_t var6 = self->pGameData->piGameDataPos[var7];
        (var3 += var8[((self->pGameData->piGameDataXSize[var7] * 20) + var6)]);
        }
    }
    if ((var3 < 0)) {
        {
        (var2 = var5);
        }
    } else {
        {
        (var2 = var3);
        }
    }
    return var2;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetCardSynchro(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int8_t var7 = 0;
    int32_t var6 = 0;
    int32_t var3 = 0;
    while (true) {
        {
        int32_t var4 = var7;
        int32_t var5 = var3;
        if ((var6 >= TCBManajer_PlayerCardCount[var2])) {
            {
            while ((var4 < TCBManajer_PlayerCardFormationCount[var2])) {
                {
                int16_t var9 = self->pGameData->piGameData[(self->pGameData->piGameDataPos[50] + (TCBManajer_PlayerCardFormation[var2][var4] * self->pGameData->piGameDataXSize[50]))];
                int16_t * var8 = self->pGameData->piGameData;
                (var3 = self->pGameData->piGameDataPos[var9]);
                (var5 += var8[((self->pGameData->piGameDataXSize[var9] * 7) + var3)]);
                (++var4);
                }
            }
            return (var5 * 10);
            }
        }
        (var3 += ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var6] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var6] + 170)] * 14)) + (TCBManajer_PlayerCardLevel[var2][var6] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var6] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var6] + 170)] * 14)) + (TCBManajer_PlayerCardLevel[var2][var6] << 1))] & 255)))));
        (++var6);
        }
    }
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetCardSynchroStock(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int8_t var7 = 0;
    int32_t var6 = 0;
    int32_t var3 = 0;
    while (true) {
        {
        int32_t var4 = var7;
        int32_t var5 = var3;
        if ((var6 >= TCBManajer_PlayerCardCount[var2])) {
            {
            while ((var4 < TCBManajer_PlayerCardFormationCount[var2])) {
                {
                int16_t var9 = self->pGameData->piGameData[(self->pGameData->piGameDataPos[50] + (TCBManajer_PlayerCardFormation[var2][var4] * self->pGameData->piGameDataXSize[50]))];
                int16_t * var8 = self->pGameData->piGameData;
                (var3 = self->pGameData->piGameDataPos[var9]);
                (var5 += var8[((self->pGameData->piGameDataXSize[var9] << 3) + var3)]);
                (++var4);
                }
            }
            return (var5 * 100);
            }
        }
        (var3 += ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var6] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var6] + 170)] << 4)) + (TCBManajer_PlayerCardLevel[var2][var6] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_PlayerCard[var2][var6] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_PlayerCard[var2][var6] + 170)] << 4)) + (TCBManajer_PlayerCardLevel[var2][var6] << 1))] & 255)))));
        (++var6);
        }
    }
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetCardVersion(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    return (TCBManajer_ConfigData[(var2 + 11400)] & 255);
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetCharDL(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    return (TCBManajer_ConfigData[(((var2 * 100) + 30) + 2)] & 255);
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetCharVersion(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    return (TCBManajer_ConfigData[(((var2 * 100) + 30) + 3)] & 255);
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetCharctorBuy(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int8_t var3;
    if ((var2 < 0)) {
        {
        (var3 = 0);
        }
    } else {
        {
        (var3 = TCBManajer_ConfigData[(((var2 * 100) + 30) + 1)]);
        }
    }
    return var3;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetConfigValue(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    int32_t var4 = (((var2 * 100) + 30) + var3);
    int8_t var5 = TCBManajer_ConfigData[var4];
    int8_t var6 = TCBManajer_ConfigData[(var4 + 1)];
    return (((TCBManajer_ConfigData[(var4 + 2)] & 255) | ((var5 & 255) << 16)) | ((var6 & 255) << 8));
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetCost(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int32_t var3 = 98;
    int32_t var4 = (TCBManajer_Level[var2] + TCBManajer_AddLevel[var2]);
    int16_t * var7 = self->ChrGameData[(var2 + 3)]->piGameData;
    int32_t var6 = self->ChrGameData[(var2 + 3)]->piGameDataPos[3];
    int32_t var5 = self->ChrGameData[(var2 + 3)]->piGameDataXSize[3];
    (var5 = var7[((var6 + 0) + 17)]);
    if ((var4 < 98)) {
        {
        (var3 = var4);
        }
    }
    for ((var4 = 0); (var4 <= var3); (++var4)) {
        {
        (var5 += self->ChrGameData[(var2 + 3)]->piGameData[((self->ChrGameData[(var2 + 3)]->piGameDataPos[7] + (self->ChrGameData[(var2 + 3)]->piGameDataXSize[7] * var4)) + 21)]);
        }
    }
    return var5;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetDeffence(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int32_t var3 = 98;
    int32_t var4 = (TCBManajer_Level[var2] + TCBManajer_AddLevel[var2]);
    int16_t * var7 = self->ChrGameData[(var2 + 3)]->piGameData;
    int32_t var6 = self->ChrGameData[(var2 + 3)]->piGameDataPos[3];
    int32_t var5 = self->ChrGameData[(var2 + 3)]->piGameDataXSize[3];
    (var5 = var7[((var6 + 0) + 14)]);
    if ((var4 < 98)) {
        {
        (var3 = var4);
        }
    }
    for ((var4 = 0); (var4 <= var3); (++var4)) {
        {
        (var5 += self->ChrGameData[(var2 + 3)]->piGameData[((self->ChrGameData[(var2 + 3)]->piGameDataPos[7] + (self->ChrGameData[(var2 + 3)]->piGameDataXSize[7] * var4)) + 3)]);
        }
    }
    return var5;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetDeffenceSelect(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int8_t var4 = 98;
    int32_t var3 = (TCBManajer_Level[var2] + TCBManajer_AddLevel[var2]);
    int16_t * var7 = self->ChrGameData[(var2 + 3)]->piGameData;
    int32_t var5 = self->ChrGameData[(var2 + 3)]->piGameDataPos[3];
    int32_t var6 = self->ChrGameData[(var2 + 3)]->piGameDataXSize[3];
    int16_t var9 = var7[((var5 + 0) + 14)];
    if ((var3 >= 98)) {
        {
        (var3 = var4);
        }
    }
    int32_t var8 = 0;
    for ((var5 = (var9 * 10)); (var8 <= var3); (++var8)) {
        {
        (var5 += (self->ChrGameData[(var2 + 3)]->piGameData[((self->ChrGameData[(var2 + 3)]->piGameDataPos[7] + (self->ChrGameData[(var2 + 3)]->piGameDataXSize[7] * var8)) + 3)] * 1000));
        }
    }
    return (var5 + 1000);
}

/* completo: 0 TODO */
int8_t * TCBMan_2_GetDownloadData(TCBMan_2 *self, GlobalWork * var1, const char * var2) {
    int8_t * var4;
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (var4 = Utility_http2data(var2));
    return var4;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetExp(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    return (TCBMan_2_GetConfigValue(self, var1, var2, 53) % 1000);
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetGDTAddTicket(TCBMan_2 *self, GlobalWork * var1, int32_t var2, bool var3) {
    int16_t var6;
    if ((TCBMan_2_isMission(self, var1) == 0)) {
        {
        int32_t var4;
        int16_t * var5;
        if (var3) {
            {
            (var5 = self->pGameData->piGameData);
            (var4 = self->pGameData->piGameDataPos[165]);
            (var2 = self->pGameData->piGameDataXSize[165]);
            (var6 = var5[((var4 + 0) + 1)]);
            }
        } else {
            {
            (var5 = self->pGameData->piGameData);
            (var2 = self->pGameData->piGameDataPos[165]);
            (var4 = self->pGameData->piGameDataXSize[165]);
            (var6 = var5[(var2 + 0)]);
            }
        }
        }
    } else if (var3) {
        {
        (var6 = self->pGameData->piGameData[((self->pGameData->piGameDataPos[165] + ((var2 + 1) * self->pGameData->piGameDataXSize[165])) + 1)]);
        }
    } else {
        {
        (var6 = self->pGameData->piGameData[(self->pGameData->piGameDataPos[165] + ((var2 + 1) * self->pGameData->piGameDataXSize[165]))]);
        }
    }
    return var6;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetGamePadKey(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int32_t var5 = 0;
    int32_t var4;
    for (int32_t var3 = 0; (var3 < Controller_GetCount(self->controller)); (var5 = var4)) {
        {
        (var4 = var5);
        if ((self->padID[var3] >= 0)) {
            {
            (var4 = (var5 | Controller_GetKey(self->controller, self->padID[var3], var2)));
            }
        }
        (++var3);
        }
    }
    return var5;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetHP(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int32_t var3 = 98;
    int32_t var4 = (TCBManajer_Level[var2] + TCBManajer_AddLevel[var2]);
    int16_t * var7 = self->ChrGameData[(var2 + 3)]->piGameData;
    int32_t var5 = self->ChrGameData[(var2 + 3)]->piGameDataPos[3];
    int32_t var6 = self->ChrGameData[(var2 + 3)]->piGameDataXSize[3];
    (var5 = var7[((var5 + 0) + 11)]);
    if ((var4 < 98)) {
        {
        (var3 = var4);
        }
    }
    for ((var4 = 0); (var4 <= var3); (++var4)) {
        {
        (var5 += self->ChrGameData[(var2 + 3)]->piGameData[(self->ChrGameData[(var2 + 3)]->piGameDataPos[7] + (self->ChrGameData[(var2 + 3)]->piGameDataXSize[7] * var4))]);
        }
    }
    return var5;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetLanguageNo(TCBMan_2 *self, GlobalWork * var1) {
    return TCBManajer_iLanguage;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetLevel(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int32_t var3 = (((var2 * 100) + 30) + 53);
    int8_t var5 = TCBManajer_ConfigData[var3];
    int8_t var4 = TCBManajer_ConfigData[(var3 + 1)];
    return (((((TCBManajer_ConfigData[(var3 + 2)] & 255) | ((var5 & 255) << 16)) | ((var4 & 255) << 8)) / 1000) - 1);
}

/* completo: 0 TODO */
ObjReq * TCBMan_2_GetNewObj(TCBMan_2 *self, GlobalWork * var1) {
    void * var3 = NULL;
    ObjReq * var4 = self->ObjStockNext;
    (self->ObjStockNext = self->ObjStockNext->next);
    if ((self->ObjStockNext == NULL)) {
        {
        (var4 = ((ObjReq *)(var3)));
        }
    } else {
        {
        (var4->prev = NULL);
        (var4->next = NULL);
        for (int32_t var2 = 0; (var2 < 13); (++var2)) {
            {
            (var4->lnk[var2] = NULL);
            }
        }
        (var4->x = 0);
        (var4->y = 0);
        (var4->z = 0);
        (var4->ox = 0);
        (var4->oy = 0);
        (var4->ano = (-1));
        (var4->img = 0);
        (var4->time = 0);
        (var4->apt = 0);
        (var4->wObjFlag = 0);
        (var4->wActFlag = 0);
        (var4->prio = (-1));
        (var4->pal = 0);
        (var4->bx = 0);
        (var4->by = 0);
        (var4->parent = NULL);
        (var4->iActPrio = 0);
        (var4->iXSpeed = 0);
        (var4->iYSpeed = 0);
        (var4->iXAccel = 0);
        (var4->iYAccel = 0);
        (var4->iLinkNum = 0);
        (var4->iAlpha = 0);
        (var4->iGlobalAlpha = 0);
        (var4->se = (-1));
        (var4->iXZoom = 100);
        (var4->iYZoom = 100);
        (var4->iXZoomObj = 100);
        (var4->iYZoomObj = 100);
        (var4->iOffsetSprXPos = 0);
        (var4->iOffsetSprYPos = 0);
        (var4->iOffsetSprXSize = 0);
        (var4->iOffsetSprYSize = 0);
        (var4->iSpriteFlag = 0);
        if ((self->pObjReqBuffer == NULL)) {
            {
            (self->pObjReqBuffer = var4);
            (var4->next = NULL);
            (var4->prev = NULL);
            (self->iObjNum = 1);
            }
        } else {
            {
            (var4->next = self->pObjReqBuffer);
            (self->pObjReqBuffer->prev = var4);
            (var4->prev = NULL);
            (self->pObjReqBuffer = var4);
            (++self->iObjNum);
            }
        }
        }
    }
    return var4;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetPutCardAttack(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int16_t * var12 = self->pGameData->piGameData;
    int32_t var4 = self->pGameData->piGameDataPos[155];
    int32_t var3 = self->pGameData->piGameDataXSize[155];
    int16_t var6 = var12[(var4 + 0)];
    (var12 = self->ChrGameData[3]->piGameData);
    (var4 = self->ChrGameData[3]->piGameDataPos[3]);
    (var3 = self->ChrGameData[3]->piGameDataXSize[3]);
    int16_t var7 = var12[((var4 + 0) + 9)];
    int32_t var5 = 0;
    for ((var4 = 0); (var4 < 8); (var5 = var3)) {
        {
        int32_t var8 = TCBMan_2_GetCardNo(self, var1, var2, var4);
        int32_t var9 = TCBMan_2_GetCardLevel(self, var1, var8);
        (var3 = var5);
        if ((var8 > 0)) {
            {
            (var3 = var5);
            if ((var9 >= 0)) {
                {
                (var5 = ((var5 + ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(var8 + 170)] + (self->pGameData->piGameDataXSize[(var8 + 170)] * 50)) + (var9 << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(var8 + 170)] + (self->pGameData->piGameDataXSize[(var8 + 170)] * 50)) + (var9 << 1))] & 255))))) + (((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(var8 + 170)] + (self->pGameData->piGameDataXSize[(var8 + 170)] * 6)) + (var9 << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(var8 + 170)] + (self->pGameData->piGameDataXSize[(var8 + 170)] * 6)) + (var9 << 1))] & 255)))) * 1000)));
                int16_t var11 = self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(var8 + 170)] + (self->pGameData->piGameDataXSize[(var8 + 170)] * 44)) + (var9 << 1)) + 1)];
                (var12 = self->pGameData->piGameData);
                int32_t var10 = self->pGameData->piGameDataPos[(var8 + 170)];
                (var3 = var5);
                if ((var7 == ((int16_t)(((var12[(((self->pGameData->piGameDataXSize[(var8 + 170)] * 44) + var10) + (var9 << 1))] & 255) | ((var11 & 255) << 8)))))) {
                    {
                    (var3 = (var5 + var6));
                    }
                }
                }
            }
            }
        }
        (++var4);
        }
    }
    return var5;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetPutCardCost(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int32_t var4 = 0;
    int32_t var5;
    for (int32_t var3 = 0; (var3 < 8); (var4 = var5)) {
        {
        int32_t var6 = TCBMan_2_GetCardNo(self, var1, var2, var3);
        int32_t var7 = TCBMan_2_GetCardLevel(self, var1, var6);
        (var5 = var4);
        if ((var6 > 0)) {
            {
            (var5 = var4);
            if ((var7 >= 0)) {
                {
                int16_t var10 = self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(var6 + 170)] + (self->pGameData->piGameDataXSize[(var6 + 170)] * 48)) + (var7 << 1)) + 1)];
                int16_t * var9 = self->pGameData->piGameData;
                int32_t var8 = self->pGameData->piGameDataPos[(var6 + 170)];
                (var5 = (var4 + ((int16_t)(((var9[(((self->pGameData->piGameDataXSize[(var6 + 170)] * 48) + var8) + (var7 << 1))] & 255) | ((var10 & 255) << 8))))));
                }
            }
            }
        }
        (++var3);
        }
    }
    return var4;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetPutCardDefence(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int16_t * var12 = self->pGameData->piGameData;
    int32_t var3 = self->pGameData->piGameDataPos[155];
    int32_t var4 = self->pGameData->piGameDataXSize[155];
    int16_t var6 = var12[(var3 + 0)];
    (var12 = self->ChrGameData[3]->piGameData);
    (var4 = self->ChrGameData[3]->piGameDataPos[3]);
    (var3 = self->ChrGameData[3]->piGameDataXSize[3]);
    int16_t var7 = var12[((var4 + 0) + 9)];
    int32_t var5 = 0;
    for ((var4 = 0); (var4 < 8); (var5 = var3)) {
        {
        int32_t var8 = TCBMan_2_GetCardNo(self, var1, var2, var4);
        int32_t var9 = TCBMan_2_GetCardLevel(self, var1, var8);
        (var3 = var5);
        if ((var8 > 0)) {
            {
            (var3 = var5);
            if ((var9 >= 0)) {
                {
                (var5 = ((var5 + ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(var8 + 170)] + (self->pGameData->piGameDataXSize[(var8 + 170)] * 52)) + (var9 << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(var8 + 170)] + (self->pGameData->piGameDataXSize[(var8 + 170)] * 52)) + (var9 << 1))] & 255))))) + (((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(var8 + 170)] + (self->pGameData->piGameDataXSize[(var8 + 170)] * 12)) + (var9 << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(var8 + 170)] + (self->pGameData->piGameDataXSize[(var8 + 170)] * 12)) + (var9 << 1))] & 255)))) * 1000)));
                int16_t var10 = self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(var8 + 170)] + (self->pGameData->piGameDataXSize[(var8 + 170)] * 44)) + (var9 << 1)) + 1)];
                (var12 = self->pGameData->piGameData);
                int32_t var11 = self->pGameData->piGameDataPos[(var8 + 170)];
                (var3 = var5);
                if ((var7 == ((int16_t)(((var12[(((self->pGameData->piGameDataXSize[(var8 + 170)] * 44) + var11) + (var9 << 1))] & 255) | ((var10 & 255) << 8)))))) {
                    {
                    (var3 = (var5 + var6));
                    }
                }
                }
            }
            }
        }
        (++var4);
        }
    }
    return var5;
}

/* completo: 0 TODO */
int8_t * TCBMan_2_GetResData2(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    return NULL;
}

/* completo: 0 TODO */
const char * TCBMan_2_GetResName2(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    int32_t var5 = (TCBManajer_iLanguage * 17);
    int32_t var4 = (var2 + var5);
    const char * * strs = NULL;
    if (((((var2 >= 6) && (var2 <= 8)) && (!Str_isEmpty(TCBManajer_slotpath))) || (!Str_isEmpty(TCBManajer_slotprefix)))) {
        {
        (strs = J2C_NEWARR(const char *, J2C_ALEN(self->strDataFolder2)));
        for (int32_t i = 0; (i < J2C_ALEN(strs)); (i++)) {
            (strs[i] = J2C_strkeep(self->strDataFolder2[i]));
        }
        (self->strDataFolder2 = self->strDataFolderC);
        }
    }
    const char * var6 = self->strDataFolder2[var4];
    const char * var7 = NULL;
    if ((var2 == 6)) {
        {
        (var7 = J2C_concat(J2C_concat(J2C_concat(TCBManajer_slotpath, var6), Utility_InttoString(2, var3)), TCBManajer_slotprefix));
        }
    } else {
        {
        switch (var2) {
        case 7:
            if ((var3 < 255)) {
                {
                (var7 = J2C_concat(var6, Utility_InttoString(2, var3)));
                }
            } else {
                {
                (var7 = J2C_concat(self->strDataFolder2[(var5 + 16)], Utility_InttoString(3, (var3 - 255))));
                }
            }
            (var7 = J2C_concat(J2C_concat(TCBManajer_slotpath, var7), TCBManajer_slotprefix));
            break;
        case 8:
            (var7 = J2C_concat(J2C_concat(J2C_concat(J2C_concat(TCBManajer_slotpath, var6), "00"), Utility_InttoString(2, var3)), TCBManajer_slotprefix));
            break;
        default:
            if (((var2 >= 2) && (var2 <= 3))) {
                {
                (var7 = J2C_concat(var6, Utility_InttoString(2, var3)));
                }
            } else if (((var2 >= 4) && (var2 <= 5))) {
                {
                (var7 = J2C_concat(var6, Utility_InttoString(2, var3)));
                }
            } else if ((var2 == 9)) {
                {
                (var7 = self->strDataFolder2[(var4 + var3)]);
                }
            } else {
                {
                (var7 = var6);
                if ((var2 != 13)) {
                    {
                    (var7 = var6);
                    if ((var2 == 1)) {
                        {
                        (var7 = var6);
                        if ((var3 > 0)) {
                            {
                            (var7 = J2C_concat(self->strDataFolder2[(var4 + 1)], Utility_InttoString(2, (var3 - 1))));
                            }
                        }
                        }
                    }
                    }
                }
                }
            }
        }
        }
    }
    if ((strs != NULL)) {
        {
        for (int32_t i = 0; (i < J2C_ALEN(strs)); (i++)) {
            {
            (self->strDataFolder2[i] = J2C_strkeep(strs[i]));
            if ((!TCBManajer_CheckSlot(self, var1, var7))) {
                (var7 = Str_replace(var7, self->strDataFolderC[i], self->strDataFolder2[i]));
            }
            }
        }
        }
    }
    return var7;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetRushCount(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    return 1;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetStagePoint(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int8_t var4 = 2;
    int8_t var3;
    if ((TCBManajer_iPlayMode == 8)) {
        {
        (var3 = var4);
        }
    } else if ((TCBManajer_iPlayMode == 2)) {
        {
        (var3 = 0);
        }
    } else {
        {
        (var3 = var4);
        if ((TCBMan_2_isMission(self, var1) == 0)) {
            {
            (var3 = var4);
            if ((TCBManajer_iPlayMode == 0)) {
                {
                switch (var2) {
                case 0:
                case 1:
                case 2:
                case 3:
                    (var3 = 1);
                    break;
                default:
                    (var3 = var4);
                }
                }
            }
            }
        }
        }
    }
    return var3;
}

/* completo: 0 TODO */
const char * TCBMan_2_GetString(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4) {
    const char * var13 = NULL;
    int32_t var6;
    int32_t var7;
    int16_t var8;
    int32_t var9;
    int16_t * var11;
    int16_t var15;
    int32_t var10000;
    int16_t var16;
    switch (var2) {
    case 0:
        (var7 = 0);
        for ((var6 = 0); (var7 < var4); (var6 += ((((var8 & 255) << 8) | (var16 & 255)) + 2))) {
            {
            (var11 = self->pGameData->piGameData);
            (var9 = self->pGameData->piGameDataPos[var3]);
            (var10000 = self->pGameData->piGameDataXSize[var3]);
            (var8 = var11[((var9 + 0) + var6)]);
            (var11 = self->pGameData->piGameData);
            (var9 = self->pGameData->piGameDataPos[var3]);
            (var10000 = self->pGameData->piGameDataXSize[var3]);
            (var16 = var11[(((var9 + 0) + var6) + 1)]);
            (++var7);
            }
        }
        (var11 = self->pGameData->piGameData);
        (var7 = self->pGameData->piGameDataPos[var3]);
        (var10000 = self->pGameData->piGameDataXSize[var3]);
        (var15 = var11[((var7 + 0) + var6)]);
        (var11 = self->pGameData->piGameData);
        (var4 = self->pGameData->piGameDataPos[var3]);
        (var10000 = self->pGameData->piGameDataXSize[var3]);
        (var8 = var11[(((var4 + 0) + var6) + 1)]);
        (var4 = (var6 + 2));
        (var6 = (((var15 & 255) << 8) | (var8 & 255)));
        break;
    case 1:
        (var7 = 0);
        for ((var6 = 0); (var7 < var4); (++var7)) {
            {
            (var11 = self->pTextData->piGameData);
            (var9 = self->pTextData->piGameDataPos[var3]);
            (var10000 = self->pTextData->piGameDataXSize[var3]);
            (var16 = var11[((var9 + 0) + var6)]);
            (var11 = self->pTextData->piGameData);
            int32_t var10 = self->pTextData->piGameDataPos[var3];
            (var10000 = self->pTextData->piGameDataXSize[var3]);
            (var6 += ((((var16 & 255) << 8) | (var11[(((var10 + 0) + var6) + 1)] & 255)) + 2));
            }
        }
        (var11 = self->pTextData->piGameData);
        (var4 = self->pTextData->piGameDataPos[var3]);
        (var10000 = self->pTextData->piGameDataXSize[var3]);
        (var15 = var11[((var4 + 0) + var6)]);
        (var11 = self->pTextData->piGameData);
        (var4 = self->pTextData->piGameDataPos[var3]);
        (var10000 = self->pTextData->piGameDataXSize[var3]);
        (var8 = var11[(((var4 + 0) + var6) + 1)]);
        (var4 = (var6 + 2));
        (var6 = (((var15 & 255) << 8) | (var8 & 255)));
        break;
    default:
        return var13;
    }
    if ((var6 > 0)) {
        {
        int8_t * var17 = J2C_NEWARR(int8_t, var6);
        for ((var7 = 0); (var7 < var6); (++var4)) {
            {
            int8_t var5;
            int16_t * var14;
            switch (var2) {
            case 0:
                (var14 = self->pGameData->piGameData);
                (var9 = self->pGameData->piGameDataPos[var3]);
                (var10000 = self->pGameData->piGameDataXSize[var3]);
                (var5 = ((int8_t)(var14[((var9 + 0) + var4)])));
                break;
            case 1:
                (var14 = self->pTextData->piGameData);
                (var9 = self->pTextData->piGameDataPos[var3]);
                (var10000 = self->pTextData->piGameDataXSize[var3]);
                (var5 = ((int8_t)(var14[((var9 + 0) + var4)])));
                break;
            default:
                (var5 = 0);
            }
            (var17[var7] = var5);
            (++var7);
            }
        }
        /* J2C_REVIEW: try/catch aproximado */
        (var13 = Str_fromBytes(var17));
        J2C_TODO("try/catch não traduzido", "Throwable");
        }
    }
    return var13;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetSynchro(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    int32_t var4 = 98;
    int32_t var3 = (TCBManajer_Level[var2] + TCBManajer_AddLevel[var2]);
    int16_t * var7 = self->ChrGameData[(var2 + 3)]->piGameData;
    int32_t var6 = self->ChrGameData[(var2 + 3)]->piGameDataPos[3];
    int32_t var5 = self->ChrGameData[(var2 + 3)]->piGameDataXSize[3];
    int16_t var8 = var7[((var6 + 0) + 8)];
    if ((var3 < 98)) {
        {
        (var4 = var3);
        }
    }
    (var3 = (var8 * 100));
    int16_t var9;
    for ((var5 = 0); (var5 <= var4); (var3 += var9)) {
        {
        (var9 = self->ChrGameData[(var2 + 3)]->piGameData[((self->ChrGameData[(var2 + 3)]->piGameDataPos[7] + (self->ChrGameData[(var2 + 3)]->piGameDataXSize[7] * var5)) + 2)]);
        (++var5);
        }
    }
    if ((var3 == 0)) {
        {
        (var2 = 1);
        }
    } else {
        {
        (var2 = var3);
        }
    }
    return var2;
}

/* completo: 0 TODO */
int32_t TCBMan_2_GetTicket(TCBMan_2 *self, GlobalWork * var1) {
    return ((TCBManajer_ConfigData[12523] & 255) | ((TCBManajer_ConfigData[12524] & 255) << 8));
}

/* completo: 0 TODO */
void TCBMan_2_ImageDrawSet(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4, int32_t var5, int32_t var6, int32_t var7, int32_t var8, int32_t var9) {
    TCB * var10 = TCBMan_2__TaskMake(self, var1, 119, var2);
    (var10->_work[0] = var3);
    (var10->_work[1] = var4);
    (var10->_work[2] = var5);
    (var10->_work[3] = var6);
    (var10->_work[4] = var7);
    (var10->_work[5] = var8);
    (var10->_work[6] = var9);
}

/* completo: 0 TODO */
bool TCBMan_2_Init(TCBMan_2 *self, GlobalWork * var1) {
    bool var4 = true;
    if ((!TCBMan_2_InitGameData(self, var1))) {
        {
        (var4 = false);
        }
    } else {
        {
        (self->iObjNum = 0);
        if ((self->SortTable != NULL)) {
            {
            (self->SortTable = NULL);
            }
        }
        if ((self->ObjStock != NULL)) {
            {
            (self->ObjStock = NULL);
            }
        }
        J2C_UNUSED(0);
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        Thread_sleep(15LL);
        (self->SortTable = J2C_NEWARR(ObjReq *, 1200));
        (self->ObjStock = J2C_NEWARR(ObjReq *, 1200));
        int32_t var2;
        for ((var2 = 0); (var2 < 1200); (++var2)) {
            {
            (self->ObjStock[var2] = NULL);
            (self->ObjStock[var2] = ObjReq_new());
            }
        }
        (self->ObjStock[0]->next = self->ObjStock[1]);
        (self->ObjStock[0]->prev = NULL);
        for ((var2 = 0); (var2 < 13); (++var2)) {
            {
            (self->ObjStock[0]->lnk[var2] = NULL);
            }
        }
        int32_t var3;
        for ((var2 = 1); (var2 < 1199); (++var2)) {
            {
            (self->ObjStock[var2]->next = self->ObjStock[(var2 + 1)]);
            (self->ObjStock[var2]->prev = self->ObjStock[(var2 - 1)]);
            for ((var3 = 0); (var3 < 13); (++var3)) {
                {
                (self->ObjStock[var2]->lnk[var3] = NULL);
                }
            }
            }
        }
        (self->ObjStock[var2]->next = NULL);
        (self->ObjStock[var2]->prev = self->ObjStock[(var2 - 1)]);
        for ((var3 = 0); (var3 < 13); (++var3)) {
            {
            (self->ObjStock[var2]->lnk[var3] = NULL);
            }
        }
        (self->ObjStockNext = self->ObjStock[0]);
        (self->pObjReqBuffer = NULL);
        for ((var2 = 0); (var2 < 31); (++var2)) {
            {
            (TCBManajer_CreatedAct[var2] = (-1));
            (TCBManajer_LoadFilter[var2] = 0);
            }
        }
        (TCBManajer_iTaskLoop = 0);
        (TCBManajer_iSkipFrame = 1);
        (TCBManajer_iSkipSpeed = 1);
        for ((var2 = 0); (var2 < 1170); (++var2)) {
            {
            (self->TCBList[var2] = NULL);
            (self->TCBList[var2] = TCB_new());
            }
        }
        (TCBManajer_tcbHead = self->TCBList[0]);
        (TCBManajer_tcbNow = self->TCBList[1]);
        (TCBManajer_tcbStock = self->TCBList[1]);
        for ((var2 = 1); (var2 < 1169); (++var2)) {
            {
            (self->TCBList[var2]->next = self->TCBList[(var2 + 1)]);
            }
        }
        (TCBManajer_tcbNow = NULL);
        for ((var2 = 0); (var2 < 31); (++var2)) {
            {
            (self->ChrGameData[var2] = PrivGameData_newGameDataInstance());
            }
        }
        (TCBManajer_iReqSENo = (-1));
        (TCBManajer_iPlayBGMNo = (-1));
        TCBManajer_InitSE(self, var1);
        if ((self->stringTexture != NULL)) {
            {
            (self->stringTexture = J2C_NEWARR(StringTexture *, 2));
            (self->stringTexture[0] = StringTexture_new());
            (self->stringTexture[1] = StringTexture_new());
            }
        }
        TCBMan_2__TaskMake(self, var1, 682, 8192);
        (TCBManajer_bPause = false);
        (TCBManajer_bDrawSkip = false);
        (TCBManajer_bDrawLoading = false);
        (TCBManajer__screeneffect[0] = 0);
        (TCBManajer__screeneffect[1] = 0);
        (TCBManajer__screeneffect[2] = 0);
        (TCBManajer__screenoffect_frame[0] = 0);
        (TCBManajer__screenoffect_frame[1] = 0);
        (TCBManajer__screenoffect_frame[2] = 0);
        (TCBManajer__screeneffect[3] = 100);
        (TCBManajer__screeneffect[4] = 100);
        (TCBManajer__screeneffect[5] = 100);
        (TCBManajer__screenoffect_frame[3] = 100);
        (TCBManajer__screenoffect_frame[4] = 100);
        (TCBManajer__screenoffect_frame[5] = 100);
        (TCBManajer_iBackXSize = 0);
        (TCBManajer_iNewsEnd = 0);
        }
    }
    return var4;
}

/* completo: 0 TODO */
void TCBMan_2_InitAutoCardBuf(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4) {
    (TCBManajer_iCardBufCount = 0);
    int32_t var6;
    int32_t var7;
    for ((var6 = 1); (var6 < 90); (++var6)) {
        {
        (var7 = TCBMan_2_GetCardLevel(self, var1, var6));
        if (((((var7 >= 0) || (var3 == (-1))) && (((var3 >= 0) || ((self->pGameData->piGameData[(self->pGameData->piGameDataPos[136] + (self->pGameData->piGameDataXSize[136] * var6))] == 1) && (var3 == (-2)))) || ((self->pGameData->piGameData[((self->pGameData->piGameDataPos[136] + (self->pGameData->piGameDataXSize[136] * var6)) + 1)] == 1) && (var3 == (-1))))) && ((((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(var6 + 170)] + (self->pGameData->piGameDataXSize[(var6 + 170)] * 48)) + (var7 << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(var6 + 170)] + (self->pGameData->piGameDataXSize[(var6 + 170)] * 48)) + (var7 << 1))] & 255)))) <= var2) || (var3 == (-1))))) {
            {
            (TCBManajer_iCardBuf[TCBManajer_iCardBufCount] = var6);
            if ((var3 == (-1))) {
                {
                (TCBManajer_bCardLevelBuf[TCBManajer_iCardBufCount] = 0);
                }
            } else {
                {
                (TCBManajer_bCardLevelBuf[TCBManajer_iCardBufCount] = ((int8_t)(var7)));
                }
            }
            (++TCBManajer_iCardBufCount);
            }
        }
        }
    }
    if ((var4 > 0)) {
        {
        int32_t var8 = (var4 - 1);
        for ((var3 = 0); (var3 < (TCBManajer_iCardBufCount - 1)); (++var3)) {
            {
            int16_t var11;
            switch (var8) {
            case 0:
                (var2 = (100 - ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 44)) + (TCBManajer_bCardLevelBuf[var3] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 44)) + (TCBManajer_bCardLevelBuf[var3] << 1))] & 255))))));
                break;
            case 1:
                (var11 = ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 50)) + (TCBManajer_bCardLevelBuf[var3] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 50)) + (TCBManajer_bCardLevelBuf[var3] << 1))] & 255)))));
                (var2 = ((((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 6)) + (TCBManajer_bCardLevelBuf[var3] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 6)) + (TCBManajer_bCardLevelBuf[var3] << 1))] & 255)))) * 1000) + var11));
                break;
            default:
                (var11 = ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 52)) + (TCBManajer_bCardLevelBuf[var3] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 52)) + (TCBManajer_bCardLevelBuf[var3] << 1))] & 255)))));
                (var2 = ((((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 12)) + (TCBManajer_bCardLevelBuf[var3] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var3] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var3] + 170)] * 12)) + (TCBManajer_bCardLevelBuf[var3] << 1))] & 255)))) * 1000) + var11));
            }
            (var4 = (var3 + 1));
            for ((var6 = var2); (var4 < TCBManajer_iCardBufCount); (var6 = var7)) {
                {
                switch (var8) {
                case 0:
                    (var2 = (100 - ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var4] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var4] + 170)] * 44)) + (TCBManajer_bCardLevelBuf[var4] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var4] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var4] + 170)] * 44)) + (TCBManajer_bCardLevelBuf[var4] << 1))] & 255))))));
                    break;
                case 1:
                    (var2 = (((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var4] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var4] + 170)] * 50)) + (TCBManajer_bCardLevelBuf[var4] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var4] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var4] + 170)] * 50)) + (TCBManajer_bCardLevelBuf[var4] << 1))] & 255)))) + (((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var4] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var4] + 170)] * 6)) + (TCBManajer_bCardLevelBuf[var4] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var4] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var4] + 170)] * 6)) + (TCBManajer_bCardLevelBuf[var4] << 1))] & 255)))) * 1000)));
                    break;
                default:
                    (var2 = (((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var4] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var4] + 170)] * 52)) + (TCBManajer_bCardLevelBuf[var4] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var4] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var4] + 170)] * 52)) + (TCBManajer_bCardLevelBuf[var4] << 1))] & 255)))) + (((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var4] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var4] + 170)] * 12)) + (TCBManajer_bCardLevelBuf[var4] << 1)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(TCBManajer_iCardBuf[var4] + 170)] + (self->pGameData->piGameDataXSize[(TCBManajer_iCardBuf[var4] + 170)] * 12)) + (TCBManajer_bCardLevelBuf[var4] << 1))] & 255)))) * 1000)));
                }
                (var7 = var6);
                if ((var2 > var6)) {
                    {
                    (var6 = TCBManajer_iCardBuf[var3]);
                    int32_t * var9 = TCBManajer_iCardBuf;
                    (var9[var3] = var9[var4]);
                    (TCBManajer_iCardBuf[var4] = var6);
                    int8_t var5 = TCBManajer_bCardLevelBuf[var3];
                    int8_t * var10 = TCBManajer_bCardLevelBuf;
                    (var10[var3] = var10[var4]);
                    (TCBManajer_bCardLevelBuf[var4] = var5);
                    (var7 = var2);
                    }
                }
                (++var4);
                }
            }
            }
        }
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_InitCard(TCBMan_2 *self, GlobalWork * var1) {
    int8_t var4 = 0;
    int32_t var3 = 0;
    while (true) {
        {
        int32_t var2 = var4;
        if ((var3 >= 90)) {
            {
            while ((var2 < self->pGameData->piGameDataYSize[160])) {
                {
                TCBMan_2_AddCard(self, var1, self->pGameData->piGameData[(self->pGameData->piGameDataPos[160] + (self->pGameData->piGameDataXSize[160] * var2))], self->pGameData->piGameData[((self->pGameData->piGameDataPos[160] + (self->pGameData->piGameDataXSize[160] * var2)) + 1)]);
                (++var2);
                }
            }
            (TCBManajer_ConfigData[11000] = 1);
            return;
            }
        }
        (TCBManajer_ConfigData[(var3 + 11000)] = 0);
        (++var3);
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_InitCharAttr(TCBMan_2 *self, GlobalWork * var1) {
    int32_t var2 = 1;
    (TCBManajer_iCardAttr[0] = 0);
    (TCBManajer_iCardAttr[1] = 0);
    (TCBManajer_iCardAttr[2] = 0);
    for ((TCBManajer_iCardAttr[3] = 0); (var2 < 90); (++var2)) {
        {
        int32_t var3 = TCBMan_2_GetCardLevel(self, var1, var2);
        if ((TCBMan_2_GetCardLevel(self, var1, var2) >= 0)) {
            {
            int32_t * var5 = TCBManajer_iCardAttr;
            int16_t var4 = self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(var2 + 170)] + (self->pGameData->piGameDataXSize[(var2 + 170)] * 44)) + (var3 << 1)) + 1)];
            int16_t var6 = ((int16_t)(((self->pGameData->piGameData[(((var3 << 1) + self->pGameData->piGameDataPos[(var2 + 170)]) + (self->pGameData->piGameDataXSize[(var2 + 170)] * 44))] & 255) | ((var4 & 255) << 8))));
            int32_t var10002 = (var5[var6]++);
            }
        }
        }
    }
}

/* completo: 0 TODO */
bool TCBMan_2_InitGameData(TCBMan_2 *self, GlobalWork * var1) {
    if ((self->pGameData != NULL)) {
        {
        GameData_Dispose(self->pGameData, var1);
        (self->pGameData = NULL);
        }
    }
    (self->pGameData = PrivGameData_newGameDataInstance());
    j2c_virt_Init_4_GlobalWork_String_int_int((void *)(self->pGameData), var1, TCBMan_2_GetResName2(self, var1, 14, 0), 3, 0);
    if ((self->pTextData != NULL)) {
        {
        GameData_Dispose(self->pTextData, var1);
        (self->pTextData = NULL);
        }
    }
    (self->pTextData = PrivGameData_newGameDataInstance());
    j2c_virt_Init_4_GlobalWork_String_int_int((void *)(self->pTextData), var1, TCBMan_2_GetResName2(self, var1, 15, 0), 3, 0);
    return true;
}

/* completo: 0 TODO */
void TCBMan_2_InitTicket(TCBMan_2 *self, GlobalWork * var1) {
    int16_t * var4 = self->pGameData->piGameData;
    int32_t var3 = self->pGameData->piGameDataPos[162];
    int32_t var2 = self->pGameData->piGameDataXSize[162];
    int16_t var5 = var4[(var3 + 0)];
    (TCBManajer_ConfigData[12523] = ((int8_t)(var5)));
    (TCBManajer_ConfigData[12524] = ((int8_t)((var5 >> 8))));
}

/* completo: 0 TODO */
void TCBMan_2_LIFE_ADD(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    if (((TCBManajer_iTimer != 0) && (TCBManajer_Life[(1 - var2)] > 0))) {
        {
        int32_t * var4 = TCBManajer_Life;
        (var4[var2] += var3);
        if ((TCBManajer_Life[var2] > TCBManajer_PlayerLife[var2])) {
            {
            (TCBManajer_Life[var2] = TCBManajer_PlayerLife[var2]);
            }
        }
        (TCBManajer_OldLife[var2] = TCBManajer_Life[var2]);
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_LIFE_DEC(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    if (((TCBManajer_iTimer != 0) && (TCBManajer_Life[(1 - var2)] > 0))) {
        {
        int16_t * var6 = self->pGameData->piGameData;
        int32_t var4 = self->pGameData->piGameDataPos[166];
        int32_t var5 = self->pGameData->piGameDataXSize[166];
        if (((var6[(var4 + 0)] == 0) || (var2 != 0))) {
            {
            (TCBManajer_OldLifeWait[var2] = 1);
            int32_t * var7 = TCBManajer_Life;
            (var7[var2] -= var3);
            if ((TCBManajer_Life[var2] < 0)) {
                {
                (TCBManajer_Life[var2] = 0);
                }
            }
            if (((TCBManajer_iPlayMode == 2) && (TCBManajer_Life[var2] == 0))) {
                {
                (TCBManajer_Life[var2] = 1);
                }
            }
            }
        }
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_MissionClear(TCBMan_2 *self, GlobalWork * var1) {
    if ((TCBManajer_ConfigData[12527] == 0)) {
        {
        (TCBManajer_ConfigData[12527] = 1);
        TCBMan_2__FILESave(self, var1);
        }
    }
}

/* completo: 0 TODO */
int32_t TCBMan_2_MissionLifeCheck(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    int8_t var4;
    if ((((TCBMan_2_isMission(self, var1) == 0) && (var3 <= 3)) && (TCBManajer_iPlayMode != 8))) {
        {
        (var4 = 1);
        }
    } else {
        {
        (var4 = 0);
        }
    }
    return var4;
}

/* completo: 0 TODO */
void TCBMan_2_MissionLoad(TCBMan_2 *self, GlobalWork * var1) {
    if ((TCBMan_2_isMission(self, var1) == 0)) {
        {
        int8_t var2 = TCBManajer_ConfigData[12528];
        (TCBManajer_iStage = var2);
        (TCBManajer_iStageCPU = var2);
        (TCBManajer_Score[0] = ((TCBManajer_ConfigData[12530] & 255) << 16));
        int32_t * var3 = TCBManajer_Score;
        (var3[0] += ((TCBManajer_ConfigData[12531] & 255) << 8));
        (var3 = TCBManajer_Score);
        (var3[0] += (TCBManajer_ConfigData[12532] & 255));
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_MissionSave(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    if (((TCBMan_2_isMission(self, var1) == 0) && (TCBManajer_iPlayMode != 8))) {
        {
        (TCBManajer_ConfigData[12528] = ((int8_t)(var2)));
        int8_t * var3 = TCBManajer_ConfigData;
        (var3[12529] = ((int8_t)((var3[12529] | (1 << var2)))));
        (TCBManajer_ConfigData[12530] = ((int8_t)((TCBManajer_Score[0] >> 16))));
        (TCBManajer_ConfigData[12531] = ((int8_t)((TCBManajer_Score[0] >> 8))));
        (TCBManajer_ConfigData[12532] = ((int8_t)(TCBManajer_Score[0])));
        }
    }
}

/* completo: 0 TODO */
bool TCBMan_2_MissionText(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    bool var3 = true;
    if (((TCBManajer_ConfigData[12529] & (1 << var2)) == 0)) {
        {
        (var3 = false);
        }
    }
    return var3;
}

/* completo: 0 TODO */
bool TCBMan_2_PushCheck(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    bool var4 = true;
    if ((J2C_absI(((TCBManajer_tcbPlayer[0]->obj->x >> 16) - (TCBManajer_tcbPlayer[1]->obj->x >> 16))) >= 240)) {
        {
        if ((var2 == 0)) {
            {
            if (((((TCBManajer_CPURand[0] % 100) < self->pGameData->piGameData[((self->pGameData->piGameDataPos[3] + (self->pGameData->piGameDataXSize[3] * 18)) + TCBManajer_CPULevel[var3])]) && ((((((((((((((TCBManajer_tcbPlayer[var3]->obj->ano == 1) || (TCBManajer_tcbPlayer[var3]->obj->ano == 2)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 3)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 5)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 6)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 7)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 8)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 9)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 4)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 81)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 10)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 11)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 12)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 0))) && (TCBManajer_Synchro[var3] >= 100))) {
                {
                return var4;
                }
            }
            }
        } else if ((((((((((((((((TCBManajer_tcbPlayer[var3]->obj->ano == 1) || (TCBManajer_tcbPlayer[var3]->obj->ano == 2)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 3)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 5)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 6)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 7)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 8)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 9)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 4)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 81)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 10)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 11)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 12)) || (TCBManajer_tcbPlayer[var3]->obj->ano == 0)) && (TCBManajer_Synchro[var3] >= 100))) {
            {
            return var4;
            }
        }
        }
    }
    (var4 = false);
    return var4;
}

/* completo: 0 TODO */
void TCBMan_2_PushSE(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    if ((TCBManajer_iReqSECount < 4)) {
        {
        (TCBManajer_iReqSEBuf[TCBManajer_iReqSECount] = TCBManajer_iReqSENo);
        (++TCBManajer_iReqSECount);
        }
    }
    (TCBManajer_iReqSENo = (-1));
}

/* completo: 0 TODO */
void TCBMan_2_ReleaseAllImage(TCBMan_2 *self, GlobalWork * var1) {
    for (int32_t var2 = 0; (var2 < 31); (++var2)) {
        {
        TCBMan_2_ReleaseImage(self, var1, var2);
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_ReleaseFramebuffer(TCBMan_2 *self, GlobalWork * var1) {
    if ((self->osb != NULL)) {
        {
        offscreen_Dispose(self->osb, var1->gl);
        (self->osb = NULL);
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_ReleaseImage(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
}

/* completo: 0 TODO */
bool TCBMan_2_RushCheck(TCBMan_2 *self, GlobalWork * var1) {
    bool var2 = true;
    if (((TCBManajer_Life[0] > 0) && (TCBManajer_Life[1] > 0))) {
        {
        if (((((((((((((TCBManajer_tcbPlayer[0]->obj->ano != 51) && (TCBManajer_tcbPlayer[0]->obj->ano != 55)) && (TCBManajer_tcbPlayer[1]->obj->ano != 51)) && (TCBManajer_tcbPlayer[1]->obj->ano != 55)) && (TCBManajer_tcbPlayer[0]->obj->ano != 61)) && (TCBManajer_tcbPlayer[0]->obj->ano != 62)) && (TCBManajer_tcbPlayer[1]->obj->ano != 61)) && (TCBManajer_tcbPlayer[1]->obj->ano != 62)) && (TCBManajer_tcbPlayer[0]->obj->ano != 312)) && (TCBManajer_tcbPlayer[1]->obj->ano != 312)) && (TCBManajer_tcbPlayer[0]->obj->ano != 310)) && (TCBManajer_tcbPlayer[1]->obj->ano != 310))) {
            {
            if (((((((((((TCBManajer_tcbPlayer[0]->md == 911) || (TCBManajer_tcbPlayer[0]->md == 912)) || (TCBManajer_tcbPlayer[0]->md == 913)) || (TCBManajer_tcbPlayer[0]->md == 914)) || (TCBManajer_tcbPlayer[0]->md == 915)) || (TCBManajer_tcbPlayer[0]->md == 911)) || (TCBManajer_tcbPlayer[0]->md == 912)) || (TCBManajer_tcbPlayer[0]->md == 913)) || (TCBManajer_tcbPlayer[0]->md == 914)) || (TCBManajer_tcbPlayer[0]->md == 915))) {
                {
                (var2 = false);
                }
            }
            }
        } else {
            {
            (var2 = false);
            }
        }
        }
    } else {
        {
        (var2 = false);
        }
    }
    return var2;
}

/* completo: 0 TODO */
bool TCBMan_2_RushGoCheck(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    bool var4 = true;
    int32_t var3 = (1 - var2);
    if ((((((((!TCBManajer_AICtrl[var2]) || (var2 != 1)) || (TCBManajer_iTimer <= 0)) || (TCBManajer_iTCBReqNum[var3] > 0)) || ((TCBManajer_tcbPlayer[var2]->wFlag & 1) != 0)) || ((TCBManajer_tcbPlayer[var2]->wFlag & 4096) != 0)) || ((J2C_absI(((TCBManajer_tcbPlayer[var2]->obj->y - 15728640) - (TCBManajer_tcbPlayer[var3]->obj->y - 15728640))) >> 16) >= 48))) {
        {
        (var4 = false);
        }
    }
    return var4;
}

/* completo: 0 TODO */
void TCBMan_2_SaveConfig(TCBMan_2 *self, GlobalWork * var1) {
    TCBMan_2__FILELoad(self, var1);
}

/* completo: 0 TODO */
bool TCBMan_2_SelfDamage(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4) {
    if ((TCBManajer_HitActNo[var2] == (-1))) {
        {
        (TCBManajer_OldLifeSet[var2] = true);
        }
    }
    if ((TCBManajer_Life[var2] <= var3)) {
        {
        (TCBManajer_Life[var2] = 1);
        }
    } else {
        {
        TCBMan_2_LIFE_DEC(self, var1, var2, var3);
        }
    }
    if ((((TCBManajer_iPlayMode == 2) || (TCBMan_2_MissionLifeCheck(self, var1, var2, TCBManajer_iStage) != 0)) && (TCBManajer_Life[var2] <= 0))) {
        {
        (TCBManajer_Life[var2] = 1);
        }
    }
    return true;
}

/* completo: 0 TODO */
void TCBMan_2_SetBinary(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4) {
    int8_t var5 = 0;
    (TCBManajer_iBinarySize = 0);
    (TCBManajer_pBinaryData = NULL);
    const char * var7 = "";
    const char * var6 = NULL;
    if ((var2 != 0)) {
        {
        (var6 = var7);
        if ((var2 == 1)) {
            {
            switch (var4) {
            case 0:
                (var6 = J2C_concat(self->strDataFolder2[6], Utility_InttoString(2, var3)));
                break;
            case 1:
                (var6 = J2C_concat(self->strDataFolder2[7], Utility_InttoString(2, var3)));
                break;
            case 2:
                (var6 = J2C_concat(self->strDataFolder2[8], Utility_InttoString(4, var3)));
                break;
            default:
                (var6 = var7);
            }
            }
        }
        }
    } else {
        {
        if ((var3 == 0)) {
            {
            return;
            }
        }
        (var6 = J2C_concat(self->strDataFolder2[16], Utility_InttoString(3, var3)));
        }
    }
    if ((Str_len(var6) > 0)) {
        {
        for ((var2 = var5); (var2 < 2); (++var2)) {
            {
            if ((var2 == 0)) {
                {
                {
                    J2CExFrame j2c_tf1;
                    static const int32_t j2c_tc1[] = { J2C_EX_Exception };
                    J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
                    if (setjmp(j2c_tf1.jb) == 0) {
                        (TCBManajer_pBinaryData = Utility_readDataRaw(var1->context, var6));
                        J2C_ex_pop(&j2c_tf1);
                    } else {
                        void *j2c_te1 = j2c_tf1.exc;
                        if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                            void * var8 = j2c_te1;
                            (void)var8;
                            (TCBManajer_pBinaryData = NULL);
                        }
                    }
                }
                }
            } else {
                {
                (TCBManajer_pBinaryData = Utility_readDataFile__0(var1->context, J2C_concat(var6, ".pac")));
                }
            }
            if ((TCBManajer_pBinaryData != NULL)) {
                {
                (TCBManajer_iBinarySize = J2C_ALEN(TCBManajer_pBinaryData));
                break;
                }
            }
            }
        }
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_SetCardNo(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4) {
    (var2 = ((((var2 * 100) + 30) + 22) + (var3 << 1)));
    (TCBManajer_ConfigData[var2] = ((int8_t)(var4)));
    (TCBManajer_ConfigData[(var2 + 1)] = ((int8_t)((var4 >> 8))));
}

/* completo: 0 TODO */
void TCBMan_2_SetCardVersion(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    (TCBManajer_ConfigData[(var2 + 11400)] = ((int8_t)(var3)));
}

/* completo: 0 TODO */
void TCBMan_2_SetCharDL(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    (TCBManajer_ConfigData[(((var2 * 100) + 30) + 2)] = 1);
}

/* completo: 0 TODO */
void TCBMan_2_SetCharVersion(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    (TCBManajer_ConfigData[(((var2 * 100) + 30) + 3)] = ((int8_t)(var3)));
}

/* completo: 0 TODO */
void TCBMan_2_SetCharVisible(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    (TCBManajer_ConfigData[(((var2 * 100) + 30) + 1)] = 1);
    TCBMan_2__FILESave(self, var1);
}

/* completo: 0 TODO */
void TCBMan_2_SetDefaultOpen(TCBMan_2 *self, GlobalWork * var1) {
    (TCBManajer_ConfigData[1] = 1);
    for (int32_t var2 = 0; (var2 < self->pGameData->piGameDataYSize[158]); (++var2)) {
        {
        if ((var2 < 13)) {
            {
            int16_t var3 = self->pGameData->piGameData[(self->pGameData->piGameDataPos[158] + (self->pGameData->piGameDataXSize[158] * var2))];
            if ((self->pGameData->piGameData[((self->pGameData->piGameDataPos[158] + (self->pGameData->piGameDataXSize[158] * var2)) + 1)] != 0)) {
                {
                (TCBManajer_ConfigData[(((var3 * 100) + 30) + 85)] = 1);
                }
            }
            (TCBManajer_ConfigData[(((var3 * 100) + 30) + 1)] = 1);
            }
        }
        }
    }
    TCBMan_2__FILESave(self, var1);
}

/* completo: 0 TODO */
void TCBMan_2_SetObj(TCBMan_2 *self, GlobalWork * var1, int32_t var2, ObjReq * var3) {
    if (((var3 != NULL) && (var3->prio != var2))) {
        {
        (var3->prio = var2);
        for ((var2 = 0); (var2 < var3->iLinkNum); (++var2)) {
            {
            if ((var3->lnk[var2] != NULL)) {
                {
                (var3->lnk[var2]->prio = var3->prio);
                }
            }
            }
        }
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_SetString(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4, int32_t var5, int32_t var6, int32_t var7, int32_t var8, int32_t var9, int32_t var10, int32_t var11, int32_t var12, int32_t var13) {
    int32_t var15 = 0;
    int32_t var18 = 255;
    int32_t var19 = 255;
    int32_t var17 = 255;
    int32_t var16;
    int32_t var10000;
    int32_t var20;
    int32_t var21;
    int16_t var22;
    int32_t var23;
    int32_t var24;
    int16_t * var33;
    int16_t var43;
    int32_t var45;
    switch (var5) {
    case 0:
        (var16 = 0);
        int16_t var44;
        int16_t var46;
        for ((var15 = 0); (var16 < var7); (var15 += ((((var44 & 255) << 8) | (var46 & 255)) + 2))) {
            {
            (var33 = self->pGameData->piGameData);
            (var21 = self->pGameData->piGameDataPos[var6]);
            (var10000 = self->pGameData->piGameDataXSize[var6]);
            (var44 = var33[((var21 + 0) + var15)]);
            (var33 = self->pGameData->piGameData);
            (var45 = self->pGameData->piGameDataPos[var6]);
            (var10000 = self->pGameData->piGameDataXSize[var6]);
            (var46 = var33[(((var45 + 0) + var15) + 1)]);
            (++var16);
            }
        }
        (var33 = self->pGameData->piGameData);
        (var16 = self->pGameData->piGameDataPos[var6]);
        (var10000 = self->pGameData->piGameDataXSize[var6]);
        (var44 = var33[((var16 + 0) + var15)]);
        (var33 = self->pGameData->piGameData);
        (var16 = self->pGameData->piGameDataPos[var6]);
        (var10000 = self->pGameData->piGameDataXSize[var6]);
        (var23 = (((var44 & 255) << 8) | (var33[(((var16 + 0) + var15) + 1)] & 255)));
        (var24 = (var15 + 2));
        break;
    case 1:
        (var16 = 0);
        for ((var15 = 0); (var16 < var7); (++var16)) {
            {
            (var33 = self->ChrGameData[(var2 + 6)]->piGameData);
            (var21 = self->ChrGameData[(var2 + 6)]->piGameDataPos[var6]);
            (var20 = self->ChrGameData[(var2 + 6)]->piGameDataXSize[var6]);
            (var22 = var33[((var21 + 0) + var15)]);
            (var33 = self->ChrGameData[(var2 + 6)]->piGameData);
            (var21 = self->ChrGameData[(var2 + 6)]->piGameDataPos[var6]);
            (var20 = self->ChrGameData[(var2 + 6)]->piGameDataXSize[var6]);
            (var15 += ((((var22 & 255) << 8) | (var33[(((var21 + 0) + var15) + 1)] & 255)) + 2));
            }
        }
        (var33 = self->ChrGameData[(var2 + 6)]->piGameData);
        (var16 = self->ChrGameData[(var2 + 6)]->piGameDataPos[var6]);
        (var7 = self->ChrGameData[(var2 + 6)]->piGameDataXSize[var6]);
        (var43 = var33[((var16 + 0) + var15)]);
        (var33 = self->ChrGameData[(var2 + 6)]->piGameData);
        (var20 = self->ChrGameData[(var2 + 6)]->piGameDataPos[var6]);
        (var7 = self->ChrGameData[(var2 + 6)]->piGameDataXSize[var6]);
        (var23 = (((var43 & 255) << 8) | (var33[(((var20 + 0) + var15) + 1)] & 255)));
        (var24 = (var15 + 2));
        break;
    case 2:
        (var16 = 0);
        for ((var15 = 0); (var16 < var7); (++var16)) {
            {
            (var33 = self->pTextData->piGameData);
            (var20 = self->pTextData->piGameDataPos[var6]);
            (var10000 = self->pTextData->piGameDataXSize[var6]);
            (var22 = var33[((var20 + 0) + var15)]);
            (var33 = self->pTextData->piGameData);
            (var21 = self->pTextData->piGameDataPos[var6]);
            (var10000 = self->pTextData->piGameDataXSize[var6]);
            (var15 += ((((var22 & 255) << 8) | (var33[(((var21 + 0) + var15) + 1)] & 255)) + 2));
            }
        }
        (var33 = self->pTextData->piGameData);
        (var16 = self->pTextData->piGameDataPos[var6]);
        (var10000 = self->pTextData->piGameDataXSize[var6]);
        (var43 = var33[((var16 + 0) + var15)]);
        (var33 = self->pTextData->piGameData);
        (var20 = self->pTextData->piGameDataPos[var6]);
        (var10000 = self->pTextData->piGameDataXSize[var6]);
        (var23 = (((var43 & 255) << 8) | (var33[(((var20 + 0) + var15) + 1)] & 255)));
        (var24 = (var15 + 2));
        break;
    case 3:
        for ((var16 = 0); (var16 < var7); (++var16)) {
            {
            (var33 = self->ChrGameData[(var2 + 3)]->piGameData);
            (var20 = self->ChrGameData[(var2 + 3)]->piGameDataPos[var6]);
            (var21 = self->ChrGameData[(var2 + 3)]->piGameDataXSize[var6]);
            (var22 = var33[((var20 + 0) + var15)]);
            (var33 = self->ChrGameData[(var2 + 3)]->piGameData);
            (var20 = self->ChrGameData[(var2 + 3)]->piGameDataPos[var6]);
            (var21 = self->ChrGameData[(var2 + 3)]->piGameDataXSize[var6]);
            (var15 += ((((var22 & 255) << 8) | (var33[(((var20 + 0) + var15) + 1)] & 255)) + 2));
            }
        }
        (var33 = self->ChrGameData[(var2 + 3)]->piGameData);
        (var16 = self->ChrGameData[(var2 + 3)]->piGameDataPos[var6]);
        (var7 = self->ChrGameData[(var2 + 3)]->piGameDataXSize[var6]);
        int16_t var40 = var33[((var16 + 0) + var15)];
        (var33 = self->ChrGameData[(var2 + 3)]->piGameData);
        (var16 = self->ChrGameData[(var2 + 3)]->piGameDataPos[var6]);
        (var20 = self->ChrGameData[(var2 + 3)]->piGameDataXSize[var6]);
        (var23 = (((var40 & 255) << 8) | (var33[(((var16 + 0) + var15) + 1)] & 255)));
        (var24 = (var15 + 2));
        break;
    default:
        return;
    }
    if ((var23 > 0)) {
        {
        switch (var5) {
        case 0:
            (var33 = self->pGameData->piGameData);
            (var2 = self->pGameData->piGameDataPos[var6]);
            (var10000 = self->pGameData->piGameDataXSize[var6]);
            (var16 = (var2 + 0));
            break;
        case 1:
            (var33 = self->ChrGameData[(var2 + 6)]->piGameData);
            (var5 = self->ChrGameData[(var2 + 6)]->piGameDataPos[var6]);
            (var2 = self->ChrGameData[(var2 + 6)]->piGameDataXSize[var6]);
            (var16 = (var5 + 0));
            break;
        case 2:
            (var33 = self->pTextData->piGameData);
            (var2 = self->pTextData->piGameDataPos[var6]);
            (var10000 = self->pTextData->piGameDataXSize[var6]);
            (var16 = (var2 + 0));
            break;
        case 3:
            (var33 = self->ChrGameData[(var2 + 3)]->piGameData);
            (var5 = self->ChrGameData[(var2 + 3)]->piGameDataPos[var6]);
            (var2 = self->ChrGameData[(var2 + 3)]->piGameDataXSize[var6]);
            (var16 = (var5 + 0));
            break;
        default:
            (var33 = NULL);
            (var16 = 0);
        }
        uint16_t * var35 = J2C_NEWARR(uint16_t, var23);
        int32_t * var34 = J2C_ARRLIT(int32_t, 1, 0);
        uint16_t var31 = 0;
        int32_t var25 = var11;
        (var15 = 0);
        (var11 = 0);
        (var7 = var10);
        int8_t var37 = 0;
        (var5 = 0);
        (var2 = 0);
        while (true) {
            {
            while (true) {
                {
                while ((var34[0] < var23)) {
                    {
                    {
                    uint16_t var14 = Utility_readChar(var33, (var16 + var24), var34, var23);
                    int32_t var26;
                    int32_t var27;
                    int32_t var28;
                    int32_t var29;
                    int32_t var30;
                    int32_t var32;
                    int8_t var47;
                    switch (var37) {
                    case 0:
                        if ((var14 == '_')) {
                            {
                            if ((var5 > 0)) {
                                {
                                TCBMan_2_DrawText(self, var1, var4, var8, var9, Str_fromCharArr(var35, 0, var5), var7, var25, var12, var18, var19, var17, var13);
                                for ((var7 = 0); (var7 < var5); (++var7)) {
                                    {
                                    (var35[var7] = 0);
                                    }
                                }
                                }
                            }
                            (var25 += (var12 + 2));
                            (var7 = var10);
                            (var5 = 0);
                            continue;
                            }
                        }
                        (var29 = var7);
                        (var28 = var18);
                        (var27 = var19);
                        (var26 = var17);
                        (var20 = var15);
                        (var21 = var11);
                        (var47 = var37);
                        (var32 = var5);
                        (var30 = var2);
                        if ((var14 == '#')) {
                            {
                            (var37 = 1);
                            continue;
                            }
                        }
                        break;
                    case 1:
                        (var31 = var14);
                        (var15 = 0);
                        (var37 = 2);
                        (var2 = 1);
                        continue;
                    case 2:
                        ;
                        const char * var36 = NULL;
                        if ((var31 == 'h')) {
                            {
                            if ((var2 < 7)) {
                                {
                                if (((var14 >= '0') && (var14 <= '9'))) {
                                    {
                                    (var15 = ((var15 << 4) | (var14 - 48)));
                                    (++var2);
                                    }
                                } else if (((var14 >= 'A') && (var14 <= 'F'))) {
                                    {
                                    (var15 = ((var15 << 4) | ((var14 - 65) + 10)));
                                    (++var2);
                                    }
                                } else if (((var14 >= 'a') && (var14 <= 'f'))) {
                                    {
                                    (var15 = ((var15 << 4) | ((var14 - 97) + 10)));
                                    (++var2);
                                    }
                                } else {
                                    {
                                    (var2 = 7);
                                    }
                                }
                                }
                            }
                            if (((var2 != 8) && (var34[0] < var23))) {
                                {
                                if ((var2 == 7)) {
                                    {
                                    (var2 = 8);
                                    }
                                }
                                continue;
                                }
                            }
                            (var2 = var7);
                            if ((var5 > 0)) {
                                {
                                (var36 = Str_fromCharArr(var35, 0, var5));
                                TCBMan_2_DrawText(self, var1, var4, var8, var9, var36, var7, var25, var12, var18, var19, var17, var13);
                                for ((var2 = 0); (var2 < var5); (++var2)) {
                                    {
                                    (var35[var2] = 0);
                                    }
                                }
                                (var2 = ((int32_t)((((float)(var7)) + StringTexture_textWidth(self->stringTexture[var4], var36, var12)))));
                                }
                            }
                            (var18 = ((var15 >> 16) & 255));
                            (var19 = ((var15 >> 8) & 255));
                            (var17 = (var15 & 255));
                            if ((var14 == '_')) {
                                {
                                (var25 += (var12 + 2));
                                (var7 = var10);
                                (var37 = 0);
                                (var5 = 0);
                                (var2 = 0);
                                }
                            } else {
                                {
                                (var35[0] = var14);
                                (var37 = 0);
                                (var5 = 1);
                                int8_t var49 = 0;
                                (var7 = var2);
                                (var2 = var49);
                                }
                            }
                            continue;
                            }
                        }
                        (var20 = var15);
                        (var21 = var2);
                        if ((var14 >= '0')) {
                            {
                            (var20 = var15);
                            (var21 = var2);
                            if ((var14 <= '9')) {
                                {
                                (var20 = ((var15 * 10) + (var14 - 48)));
                                if ((var2 <= 0)) {
                                    {
                                    (var21 = 1);
                                    }
                                } else {
                                    {
                                    (var21 = (var2 * 10));
                                    }
                                }
                                }
                            }
                            }
                        }
                        if ((((var14 >= '0') && (var14 <= '9')) && (var34[0] < var23))) {
                            {
                            (var15 = var21);
                            (var21 = var5);
                            (var5 = var11);
                            (var2 = var20);
                            (var11 = var21);
                            goto J2C_BRK_1;
                            }
                        }
                        if ((var31 == 'c')) {
                            {
                            (var29 = var7);
                            if ((var5 > 0)) {
                                {
                                (var36 = Str_fromCharArr(var35, 0, var5));
                                TCBMan_2_DrawText(self, var1, var4, var8, var9, var36, var7, var25, var12, var18, var19, var17, var13);
                                for ((var2 = 0); (var2 < var5); (++var2)) {
                                    {
                                    (var35[var2] = 0);
                                    }
                                }
                                (var29 = ((int32_t)((((float)(var7)) + StringTexture_textWidth(self->stringTexture[var4], var36, var12)))));
                                }
                            }
                            (var2 = 0);
                            (var28 = self->TextColor[(var20 * 3)]);
                            (var27 = self->TextColor[((var20 * 3) + 1)]);
                            (var26 = self->TextColor[((var20 * 3) + 2)]);
                            (var45 = var21);
                            (var6 = var11);
                            }
                        } else {
                            {
                            (var29 = var7);
                            (var28 = var18);
                            (var27 = var19);
                            (var26 = var17);
                            (var6 = var11);
                            (var2 = var5);
                            (var45 = var21);
                            if ((var31 == 'a')) {
                                {
                                (var6 = TCBMan_2_GetCardLevel(self, var1, var3));
                                (var2 = var6);
                                if ((var6 < 0)) {
                                    {
                                    (var2 = 0);
                                    }
                                }
                                int16_t var39;
                                switch (var20) {
                                case 1:
                                    (var2 = TCBMan_2_GetCardLevel(self, var1, var3));
                                    break;
                                case 2:
                                    (var39 = self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(var3 + 170)] + (self->pGameData->piGameDataXSize[(var3 + 170)] * 48)) + (var2 << 1)) + 1)]);
                                    (var2 = ((int16_t)(((self->pGameData->piGameData[(((var2 << 1) + self->pGameData->piGameDataPos[(var3 + 170)]) + (self->pGameData->piGameDataXSize[(var3 + 170)] * 48))] & 255) | ((var39 & 255) << 8)))));
                                    break;
                                case 3:
                                    (var39 = self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(var3 + 170)] + (self->pGameData->piGameDataXSize[(var3 + 170)] * 50)) + (var2 << 1)) + 1)]);
                                    (var2 = ((int16_t)(((self->pGameData->piGameData[(((var2 << 1) + self->pGameData->piGameDataPos[(var3 + 170)]) + (self->pGameData->piGameDataXSize[(var3 + 170)] * 50))] & 255) | ((var39 & 255) << 8)))));
                                    break;
                                case 4:
                                    (var39 = self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(var3 + 170)] + (self->pGameData->piGameDataXSize[(var3 + 170)] * 52)) + (var2 << 1)) + 1)]);
                                    (var2 = ((int16_t)(((self->pGameData->piGameData[(((var2 << 1) + self->pGameData->piGameDataPos[(var3 + 170)]) + (self->pGameData->piGameDataXSize[(var3 + 170)] * 52))] & 255) | ((var39 & 255) << 8)))));
                                    break;
                                default:
                                    (var2 = var11);
                                }
                                if (((var20 == 1) && (var2 < 0))) {
                                    {
                                    (var6 = (var5 + 1));
                                    (var35[var5] = '-');
                                    (var11 = (var6 + 1));
                                    (var35[var6] = '-');
                                    (var5 = (var11 + 1));
                                    (var35[var11] = '-');
                                    (var29 = var7);
                                    (var28 = var18);
                                    (var27 = var19);
                                    (var26 = var17);
                                    (var6 = var2);
                                    (var2 = var5);
                                    (var45 = var21);
                                    }
                                } else {
                                    {
                                    (var6 = 100000);
                                    bool var42 = false;
                                    while (true) {
                                        {
                                        if ((var6 <= 0)) {
                                            {
                                            (var45 = var6);
                                            (var6 = var2);
                                            (var2 = var5);
                                            (var29 = var7);
                                            (var28 = var18);
                                            (var27 = var19);
                                            (var26 = var17);
                                            break;
                                            }
                                        }
                                        {
                                        (var21 = (var2 / var6));
                                        if (((var21 == 0) && (!var42))) {
                                            {
                                            (var11 = var5);
                                            if ((var6 != 1)) {
                                                {
                                                goto J2C_BRK_2;
                                                }
                                            }
                                            }
                                        }
                                        (var42 = true);
                                        (var35[var5] = ((uint16_t)((var21 + 48))));
                                        (var11 = (var5 + 1));
                                        }
                                        J2C_BRK_2:;
                                        (var2 %= var6);
                                        (var6 /= 10);
                                        (var5 = var11);
                                        }
                                    }
                                    }
                                }
                                }
                            }
                            }
                        }
                        int8_t var41 = 0;
                        int8_t var48 = 0;
                        if (((var14 >= '0') && (var14 <= '9'))) {
                            {
                            (var15 = var45);
                            (var11 = var2);
                            (var5 = var6);
                            (var2 = var20);
                            (var37 = var41);
                            (var7 = var29);
                            (var18 = var28);
                            (var19 = var27);
                            (var17 = var26);
                            goto J2C_BRK_1;
                            }
                        }
                        if ((var14 == '_')) {
                            {
                            if ((var2 > 0)) {
                                {
                                TCBMan_2_DrawText(self, var1, var4, var8, var9, Str_fromCharArr(var35, 0, var2), var29, var25, var12, var28, var27, var26, var13);
                                for ((var5 = 0); (var5 < var2); (++var5)) {
                                    {
                                    (var35[var5] = 0);
                                    }
                                }
                                }
                            }
                            (var25 += (var12 + 2));
                            (var7 = var10);
                            (var5 = 0);
                            (var18 = var28);
                            (var19 = var27);
                            (var17 = var26);
                            (var15 = var20);
                            (var11 = var6);
                            (var37 = var48);
                            (var2 = var45);
                            continue;
                            }
                        }
                        int8_t var38 = 0;
                        (var30 = var45);
                        (var32 = var2);
                        (var47 = var38);
                        (var21 = var6);
                        break;
                    default:
                        (var21 = var5);
                        (var5 = var11);
                        (var20 = var15);
                        (var15 = var2);
                        (var11 = var21);
                        (var2 = var20);
                        goto J2C_BRK_1;
                    }
                    (var35[var32] = var14);
                    (var15 = var30);
                    (var11 = (var32 + 1));
                    (var37 = var47);
                    (var5 = var21);
                    (var2 = var20);
                    (var7 = var29);
                    (var18 = var28);
                    (var19 = var27);
                    (var17 = var26);
                    }
                    J2C_BRK_1:;
                    (var21 = var5);
                    (var5 = var11);
                    (var20 = var15);
                    (var15 = var2);
                    (var11 = var21);
                    (var2 = var20);
                    }
                }
                if ((var5 > 0)) {
                    {
                    TCBMan_2_DrawText(self, var1, var4, var8, var9, Str_fromCharArr(var35, 0, var5), var7, var25, var12, var18, var19, var17, var13);
                    }
                }
                return;
                }
            }
            }
        }
        }
    }
}

/* completo: 0 TODO */
int32_t TCBMan_2_SmapDataCount(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    return 0;
}

/* completo: 0 TODO */
bool TCBMan_2_SmapDataEnd(TCBMan_2 *self, GlobalWork * var1) {
    return true;
}

/* completo: 0 TODO */
int32_t TCBMan_2_SmapDataError(TCBMan_2 *self, GlobalWork * var1) {
    return 0;
}

/* completo: 0 TODO */
bool TCBMan_2_SmapDataInit(TCBMan_2 *self, GlobalWork * var1) {
    return false;
}

/* completo: 0 TODO */
int32_t TCBMan_2_SmapDataNo(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    return (-1);
}

/* completo: 0 TODO */
const char * TCBMan_2_SmapDataURL(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    return NULL;
}

/* completo: 0 TODO */
int32_t TCBMan_2_SmapDataVersion(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    return 0;
}

/* completo: 0 TODO */
void TCBMan_2_SoundLoad(TCBMan_2 *self, GlobalWork * var1) {
    SoundEffect_releaseAudio(SoundEffect_getInstance());
    for (int32_t var2 = 3; (var2 <= 4); (++var2)) {
        {
        (self->ChrSoundCount[var2] = GameData_getSoundCount(self->ChrGameData[var2]));
        for (int32_t var3 = 0; (var3 < GameData_getSoundCount(self->ChrGameData[var2])); (++var3)) {
            {
            if ((SoundEffect_loadAudioTrack(SoundEffect_getInstance(), var1->context, GameData_getSoundData(self->ChrGameData[var2], var3)) < 0)) {
                {
                SoundEffect_releaseAudio(SoundEffect_getInstance());
                return;
                }
            }
            }
        }
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_SpriteRun(TCBMan_2 *self, ObjReq * var1) {
    if ((var1 != NULL)) {
        {
        int32_t var2 = (var1->acttype & (-1044481));
        if (((var1->iSpriteFlag != 0) && (GameData_getSprite(self->ChrGameData[var2]) != NULL))) {
            {
            SpriteData_getData__0(GameData_getSprite(self->ChrGameData[var2]));
            if ((var1->iSpriteStatus[18] == 0)) {
                {
                int32_t * var3 = var1->iSpriteStatus;
                int32_t var10002 = (var3[5]++);
                if ((var1->iSpriteStatus[5] < var1->iSpriteStatus[2])) {
                    {
                    (var3 = var1->iSpriteStatus);
                    (var3[20] += var1->iSpriteStatus[23]);
                    }
                } else if ((var1->iSpriteStatus[16] == 0)) {
                    {
                    (var1->iSpriteStatus[18] = 1);
                    }
                } else {
                    {
                    (var1->iSpriteStatus[5] = 0);
                    (var1->iSpriteStatus[20] = var1->iSpriteStatus[19]);
                    int32_t * var4 = var1->iSpriteStatus;
                    (var10002 = (var4[17]++));
                    }
                }
                }
            }
            }
        }
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_SpriteSet(TCBMan_2 *self, ObjReq * var1, int32_t var2) {
    if (((var1->acttype & 1044480) == 0)) {
        {
        int32_t var3 = var1->acttype;
        if ((GameData_getSprite(self->ChrGameData[var3]) != NULL)) {
            {
            (var1->iSpriteFlag = 1);
            int8_t * var4 = SpriteData_getData__0(GameData_getSprite(self->ChrGameData[var3]));
            (var1->iSpriteStatus[1] = var2);
            (var1->iSpriteStatus[19] = Utility_getPackPos(var4, var2, 0));
            (var1->iSpriteStatus[21] = ((int16_t)(((var4[var1->iSpriteStatus[19]] & 255) | ((var4[(var1->iSpriteStatus[19] + 1)] & 255) << 8)))));
            (var1->iSpriteStatus[3] = ((int16_t)(((var4[(var1->iSpriteStatus[19] + 2)] & 255) | ((var4[((var1->iSpriteStatus[19] + 2) + 1)] & 255) << 8)))));
            (var1->iSpriteStatus[22] = ((int16_t)(((var4[(var1->iSpriteStatus[19] + 4)] & 255) | ((var4[((var1->iSpriteStatus[19] + 4) + 1)] & 255) << 8)))));
            (var1->iSpriteStatus[4] = ((int16_t)(((var4[(var1->iSpriteStatus[19] + 6)] & 255) | ((var4[((var1->iSpriteStatus[19] + 6) + 1)] & 255) << 8)))));
            (var1->iSpriteStatus[2] = ((int16_t)(((var4[(var1->iSpriteStatus[19] + 8)] & 255) | ((var4[((var1->iSpriteStatus[19] + 8) + 1)] & 255) << 8)))));
            int32_t * var5 = var1->iSpriteStatus;
            int8_t var6 = var4[(var1->iSpriteStatus[19] + 10)];
            (var5[16] = ((int16_t)((((var4[((var1->iSpriteStatus[19] + 10) + 1)] & 255) << 8) | (var6 & 255)))));
            int32_t * var7 = var1->iSpriteStatus;
            (var7[19] += 16);
            (var1->iSpriteStatus[20] = var1->iSpriteStatus[19]);
            (var1->iSpriteStatus[18] = 0);
            (var1->iSpriteStatus[17] = 0);
            (var1->iSpriteStatus[5] = 0);
            (var1->iSpriteStatus[23] = (var1->iSpriteStatus[21] * var1->iSpriteStatus[3]));
            if ((var1->iSpriteStatus[2] <= 0)) {
                {
                (var1->iSpriteStatus[18] = 1);
                }
            }
            TCBMan_2_SpriteRun(self, var1);
            }
        }
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_StartPlayerAttack(TCBMan_2 *self, GlobalWork * var1) {
    int32_t var4 = TCBManajer_tcbNow->_work[0];
    int32_t var5 = (1 - var4);
    TCB * var6 = TCBManajer_tcbPlayer[var4];
    (var6->wFlag &= (-4098));
    if ((TCBManajer_CancelTime[var4] > 0)) {
        {
        (var6 = TCBManajer_tcbPlayer[var5]);
        (var6->iHitStop <<= 1);
        (TCBManajer_tcbNow->iHitStop = 0);
        }
    }
    if ((TCBManajer_PlayerXPos[var4] != TCBManajer_PlayerXPos[var5])) {
        {
        ObjReq * var11;
        if ((TCBManajer_PlayerXPos[var4] < TCBManajer_PlayerXPos[var5])) {
            {
            (var11 = TCBManajer_objExec);
            (var11->wObjFlag &= (-17));
            }
        } else {
            {
            (var11 = TCBManajer_objExec);
            (var11->wObjFlag |= 16);
            }
        }
        }
    }
    TCBMan_2__SetObj(self, var1, ((var4 << 2) + 150));
    (TCBManajer_PlayerAttack[var4] = 1);
    (TCBManajer_PlayerHitStop[var4] = 10);
    (TCBManajer_DamageHitBack[var4] = 0);
    (TCBManajer_GuardHitBack[var4] = 13);
    (TCBManajer_CancelTime[var4] = 0);
    (TCBManajer_DamageHitActNo[var5] = 0);
    (TCBManajer_PlayerSearch[var4] = false);
    (TCBManajer_SpecialBulletNumber[var4] = 0);
    (TCBManajer_tcbNow->iHitStop = 0);
    int32_t var3 = TCBManajer_SpecialType[var4];
    (TCBManajer_SpecialKind[var4] = ((int16_t)((((self->ChrGameData[(var4 + 3)]->piGameData[((self->ChrGameData[(var4 + 3)]->piGameDataPos[4] + ((var3 << 1) * self->ChrGameData[(var4 + 3)]->piGameDataXSize[4])) + 1)] << 8) & 0xff00) | self->ChrGameData[(var4 + 3)]->piGameData[(self->ChrGameData[(var4 + 3)]->piGameDataPos[4] + ((var3 << 1) * self->ChrGameData[(var4 + 3)]->piGameDataXSize[4]))]))));
    int16_t var2 = ((int16_t)((((self->ChrGameData[(var4 + 3)]->piGameData[(((self->ChrGameData[(var4 + 3)]->piGameDataPos[4] + ((var3 << 1) * self->ChrGameData[(var4 + 3)]->piGameDataXSize[4])) + 2) + 1)] << 8) & 0xff00) | self->ChrGameData[(var4 + 3)]->piGameData[((self->ChrGameData[(var4 + 3)]->piGameDataPos[4] + ((var3 << 1) * self->ChrGameData[(var4 + 3)]->piGameDataXSize[4])) + 2)])));
    if (((TCBManajer_SpecialType[var4] == 14) || (TCBManajer_SpecialType[var4] == 15))) {
        {
        (TCBManajer_AngryOn[var4] = true);
        }
    }
    if (((((((TCBManajer_objExec->ano >= 40) && (TCBManajer_objExec->ano != 89)) && (TCBManajer_objExec->ano != 80)) && (TCBManajer_objExec->ano < 93)) && (var2 >= 40)) && ((TCBManajer_SpecialType[var4] < 9) || (TCBManajer_SpecialType[var4] > 12)))) {
        {
        (var6 = TCBMan_2__TaskMake(self, var1, 965, 13598));
        (var6->_work[0] = 8);
        (var6->_work[3] = TCBManajer_PlayerXPos[var4]);
        (var6->_work[4] = TCBManajer_PlayerYPos[var4]);
        (var6->_work[5] = 0);
        }
    }
    (TCBManajer_objExec->ano = 0);
    TCBManajer__SetAct(self, var1, TCBManajer_objExec->acttype, var2);
    int8_t var9;
    if ((TCBManajer_PlayerYPos[var4] >= (TCBManajer_PlayerYPos[var5] + 3342336))) {
        {
        (var9 = 17);
        }
    } else if ((TCBManajer_PlayerYPos[var4] <= (TCBManajer_PlayerYPos[var5] - 2424832))) {
        {
        (var9 = 18);
        }
    } else {
        {
        (var9 = 2);
        }
    }
    int32_t * var7 = TCBManajer_BulletAction[var4];
    int16_t var10 = self->ChrGameData[(var4 + 3)]->piGameData[(((self->ChrGameData[(var4 + 3)]->piGameDataPos[4] + ((var3 << 1) * self->ChrGameData[(var4 + 3)]->piGameDataXSize[4])) + (var9 << 1)) + 1)];
    (var7[0] = ((int16_t)((self->ChrGameData[(var4 + 3)]->piGameData[(((var9 << 1) + self->ChrGameData[(var4 + 3)]->piGameDataPos[4]) + ((var3 << 1) * self->ChrGameData[(var4 + 3)]->piGameDataXSize[4]))] | ((var10 << 8) & 0xff00)))));
    int32_t * var12 = TCBManajer_BulletAction[var4];
    (var2 = self->ChrGameData[(var4 + 3)]->piGameData[(((self->ChrGameData[(var4 + 3)]->piGameDataPos[4] + ((var3 << 1) * self->ChrGameData[(var4 + 3)]->piGameDataXSize[4])) + 6) + 1)]);
    int16_t * var8 = self->ChrGameData[(var4 + 3)]->piGameData;
    (var5 = self->ChrGameData[(var4 + 3)]->piGameDataPos[4]);
    (var12[1] = ((int16_t)((var8[(((self->ChrGameData[(var4 + 3)]->piGameDataXSize[4] * (var3 << 1)) + var5) + 6)] | ((var2 << 8) & 0xff00)))));
}

/* completo: 0 TODO */
void TCBMan_2_SwapGameData(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    GameData * var6 = self->ChrGameData[var2];
    GameData * * var5 = self->ChrGameData;
    (var5[var2] = var5[var3]);
    (self->ChrGameData[var3] = var6);
    int32_t var4 = TCBManajer_LoadData[var2];
    int32_t * var7 = TCBManajer_LoadData;
    (var7[var2] = var7[var3]);
    (TCBManajer_LoadData[var3] = var4);
    (var4 = TCBManajer_CreatedAct[var2]);
    (var7 = TCBManajer_CreatedAct);
    (var7[var2] = var7[var3]);
    (TCBManajer_CreatedAct[var3] = var4);
    (var4 = TCBManajer_Create[var2]);
    (var7 = TCBManajer_Create);
    (var7[var2] = var7[var3]);
    (TCBManajer_Create[var3] = var4);
}

/* completo: 0 TODO */
bool TCBMan_2_TapGuradCnacelCheck(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4) {
    bool var5;
    if ((TCBManajer_iControlType[var2] == 2)) {
        {
        (var3 -= 50);
        (var4 -= 50);
        if ((((((TCBManajer_TapXBT[var2] > var3) && (TCBManajer_TapXBT[var2] < (var3 + 100))) && (TCBManajer_TapYBT[var2] > var4)) && (TCBManajer_TapYBT[var2] < (var4 + 100))) && ((var2 == 0) || (TCBManajer_iPlayMode == 8)))) {
            {
            (var5 = true);
            return var5;
            }
        }
        }
    }
    (var5 = false);
    return var5;
}

/* completo: 0 TODO */
void TCBMan_2_TextGDTString(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4, int32_t var5, int32_t var6, int32_t var7, int32_t var8, int32_t var9) {
    TCBMan_2_TextGDTStringAlpha(self, var1, var2, var3, var4, var5, var6, var7, var8, var9, 0);
}

/* completo: 0 TODO */
void TCBMan_2_TextGDTStringAlpha(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4, int32_t var5, int32_t var6, int32_t var7, int32_t var8, int32_t var9, int32_t var10) {
    TCBMan_2_SetString(self, var1, 0, 0, var2, 2, var3, var4, var5, var6, var7, var8, var9, var10);
}

/* completo: 0 TODO */
void TCBMan_2_Voice(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4) {
    if ((var2 != 0)) {
        {
        if (((var3 == 1) && (80 <= var4))) {
            {
            (var2 = (var4 + self->ChrSoundCount[3]));
            }
        } else {
            {
            (var2 = var4);
            if ((80 > var4)) {
                {
                (var2 = (var4 - 1));
                }
            }
            }
        }
        (TCBManajer_iReqSENo = var2);
        TCBMan_2_PushSE(self, var1, var2);
        }
    } else if ((self->ChrGameData[(var3 + 3)]->piGameData[(self->ChrGameData[(var3 + 3)]->piGameDataPos[36] + (self->ChrGameData[(var3 + 3)]->piGameDataXSize[36] * var4))] > 0)) {
        {
        int16_t var5 = self->ChrGameData[(var3 + 3)]->piGameData[(self->ChrGameData[(var3 + 3)]->piGameDataPos[36] + (self->ChrGameData[(var3 + 3)]->piGameDataXSize[36] * var4))];
        if (((var3 == 1) && (80 <= var5))) {
            {
            (var2 = (var5 + self->ChrSoundCount[3]));
            }
        } else {
            {
            (var2 = var5);
            if ((80 > var5)) {
                {
                (var2 = (var5 - 1));
                }
            }
            }
        }
        (TCBManajer_iReqSENo = var2);
        TCBMan_2_PushSE(self, var1, var2);
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2_WorkInitialize(TCBMan_2 *self, GlobalWork * var1) {
    (TCBManajer_iFade = 0);
    (TCBManajer_bClrBack = true);
    (TCBManajer_iClrR = 0);
    (TCBManajer_iClrG = 0);
    (TCBManajer_iClrB = 0);
    (TCBManajer_SoftKey[0] = (-1));
    (TCBManajer_SoftKey[1] = (-1));
    (TCBManajer_SetSoftKey[0] = (-1));
    (TCBManajer_SetSoftKey[1] = (-1));
    (TCBManajer_iSystemFix = 0);
    (TCBManajer_iSkipFrame = 1);
}

/* completo: 0 TODO */
void TCBMan_2__ActReq(TCBMan_2 *self, GlobalWork * var1) {
    ObjReq * var3 = TCBManajer_tcbNow->obj;
    TCBManajer__ActReqMain(self, var1, var3);
    for (int32_t var2 = 0; (var2 < 13); (++var2)) {
        {
        if ((var3->lnk[var2] != NULL)) {
            {
            TCBManajer__ActReqMain(self, var1, var3->lnk[var2]);
            }
        }
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2__FILELoad(TCBMan_2 *self, GlobalWork * var1) {
    (TCBManajer_ConfigDataInit = true);
    bool var10001;
    int8_t * volatile var4;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (var4 = Utility_readDataFile__0(var1->context, "save.bin"));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * var3 = j2c_te1;
                (void)var3;
                (var10001 = false);
                return;
            }
        }
    }
    if ((var4 != NULL)) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        J2C_arraycopy(var4, 0, TCBManajer_ConfigData, 0, J2C_ALEN(var4), sizeof(*(TCBManajer_ConfigData)));
        (TCBManajer_ConfigDataInit = false);
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2__FILESave(TCBMan_2 *self, GlobalWork * var1) {
    Utility_writeDataFile__0(var1->context, "save.bin", TCBManajer_ConfigData, false);
}

/* completo: 0 TODO */
void TCBMan_2__FILESaveLen(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    Utility_writeDataFile__2("save.bin", TCBManajer_ConfigData, var2, var3, var2, false);
}

/* completo: 0 TODO */
void TCBMan_2__LinkAdd(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4) {
    ObjReq * var6 = TCBManajer_tcbNow->obj;
    if ((var6->iLinkNum < 13)) {
        {
        int32_t var5 = var6->iLinkNum;
        ObjReq * var7 = TCBMan_2_GetNewObj(self, var1);
        (var6->lnk[var5] = var7);
        if ((var7 != NULL)) {
            {
            (++var6->iLinkNum);
            (var6->lnk[var5]->acttype = var6->acttype);
            (var6->lnk[var5]->prio = var6->prio);
            (var6->lnk[var5]->ano = var2);
            (var6->lnk[var5]->apt = 0);
            (var6->lnk[var5]->pat = 0);
            (var6->lnk[var5]->x = var3);
            (var6->lnk[var5]->y = var4);
            (var6->lnk[var5]->parent = var6);
            (var6->lnk[var5]->time = 0);
            if (((var6->acttype & 1044480) == 0)) {
                {
                int16_t var11 = ((int16_t)((((GameData_getData(self->ChrGameData[var6->acttype], 3)[5] & 255) << 8) | (GameData_getData(self->ChrGameData[var6->acttype], 3)[4] & 255))));
                int16_t var8 = ((int16_t)((((GameData_getData(self->ChrGameData[var6->acttype], 3)[7] & 255) << 8) | (GameData_getData(self->ChrGameData[var6->acttype], 3)[6] & 255))));
                int8_t var9 = GameData_getData(self->ChrGameData[var6->acttype], 3)[(((var6->lnk[var5]->ano << 1) + var11) + 1)];
                int16_t var10 = ((int16_t)(((GameData_getData(self->ChrGameData[var6->acttype], 3)[(var11 + (var6->lnk[var5]->ano << 1))] & 255) | ((var9 & 255) << 8))));
                if ((var10 != (-1))) {
                    {
                    (var2 = ((var10 << 2) + var8));
                    int8_t var12 = GameData_getData(self->ChrGameData[var6->acttype], 3)[var2];
                    (++var2);
                    (var6->lnk[var5]->mpt = GameData_getData(self->ChrGameData[var6->acttype], 3)[var2]);
                    (++var2);
                    if (((var12 & 4) != 0)) {
                        {
                        (var6->lnk[var5]->iActPrio = GameData_getData(self->ChrGameData[var6->acttype], 3)[var2]);
                        (++var2);
                        }
                    } else {
                        {
                        (var6->lnk[var5]->iActPrio = 0);
                        }
                    }
                    (var3 = var2);
                    if (((var12 & 2) != 0)) {
                        {
                        (var3 = ((var2 + (GameData_getData(self->ChrGameData[var6->acttype], 3)[var2] * 6)) + 1));
                        }
                    }
                    (var6->lnk[var5]->apt = var3);
                    (var6->lnk[var5]->prio = var6->prio);
                    (var7 = var6->lnk[var5]);
                    (var7->wObjFlag |= var6->wObjFlag);
                    (var6->lnk[var5]->wActFlag = 0);
                    TCBManajer__ActReqMain(self, var1, var6->lnk[var5]);
                    }
                }
                }
            }
            }
        }
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2__SetObj(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    TCBMan_2_SetObj(self, var1, var2, TCBManajer_tcbNow->obj);
}

/* completo: 0 TODO */
void TCBMan_2__SetObjFlag(TCBMan_2 *self, GlobalWork * var1, ObjReq * var2, int32_t var3, bool var4) {
    int8_t var6 = 0;
    int32_t var5 = 0;
    ObjReq * var7;
    if (var4) {
        {
        for ((var2->wObjFlag |= var3); (var5 < var2->iLinkNum); (++var5)) {
            {
            if ((var2->lnk[var5] != NULL)) {
                {
                (var7 = var2->lnk[var5]);
                (var7->wObjFlag |= var3);
                }
            }
            }
        }
        }
    } else {
        {
        (var2->wObjFlag &= (~var3));
        for ((var5 = var6); (var5 < var2->iLinkNum); (++var5)) {
            {
            if ((var2->lnk[var5] != NULL)) {
                {
                (var7 = var2->lnk[var5]);
                (var7->wObjFlag &= (~var3));
                }
            }
            }
        }
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2__SetSize(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4, int32_t var5) {
    ObjReq * var6 = TCBManajer_tcbNow->obj;
    (var6->x = var2);
    (var6->y = var3);
    (var6->ox = var4);
    (var6->oy = var5);
}

/* completo: 0 TODO */
void TCBMan_2__SetXY(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    ObjReq * var5 = TCBManajer_tcbNow->obj;
    (var5->x = var2);
    (var5->y = var3);
    for (int32_t var4 = 0; (var4 < var5->iLinkNum); (++var4)) {
        {
        if ((var5->lnk[var4] != NULL)) {
            {
            (var5->lnk[var4]->x = var2);
            (var5->lnk[var4]->y = var3);
            }
        }
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2__SetXYObj(TCBMan_2 *self, GlobalWork * var1, ObjReq * var2, int32_t var3, int32_t var4) {
    (var2->x = var3);
    (var2->y = var4);
}

/* completo: 0 TODO */
void TCBMan_2__TFlag(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4) {
    TCB * var6 = TCBManajer_tcbHead;
    while ((var6->next != NULL)) {
        {
        TCB * var5 = var6->next;
        (var6 = var5);
        if ((var5->prio >= var2)) {
            {
            (var6 = var5);
            if ((var5->prio <= var3)) {
                {
                (var5->wFlag = var4);
                (var6 = var5);
                }
            }
            }
        }
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2__TKill(TCBMan_2 *self, GlobalWork * var1) {
    (TCBManajer_tcbNow->act = false);
    if ((TCBManajer_tcbNow->obj != NULL)) {
        {
        TCBManajer__KillObj(self, var1, TCBManajer_tcbNow->obj);
        (TCBManajer_tcbNow->obj = NULL);
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2__TKilx(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    TCB * var4 = TCBManajer_tcbHead;
    while ((var4->next != NULL)) {
        {
        TCB * var5 = var4->next;
        (var4 = var5);
        if ((var5->prio >= var2)) {
            {
            (var4 = var5);
            if ((var5->prio <= var3)) {
                {
                (var5->act = false);
                (var4 = var5);
                if ((var5->obj != NULL)) {
                    {
                    TCBManajer__KillObj(self, var1, var5->obj);
                    (var5->obj = NULL);
                    (var4 = var5);
                    }
                }
                }
            }
            }
        }
        }
    }
}

/* completo: 0 TODO */
void TCBMan_2__TLoop(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    if ((TCBManajer_tcbNow->lp == 0)) {
        {
        (TCBManajer_tcbNow->lp = var2);
        }
    } else {
        {
        TCB * var4 = TCBManajer_tcbNow;
        (--var4->lp);
        if ((TCBManajer_tcbNow->lp == 0)) {
            {
            (TCBManajer_tcbNow->md = var3);
            }
        }
        }
    }
}

/* completo: 0 TODO */
TCB * TCBMan_2__TaskMake(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    TCB * var4 = TCBManajer_tcbStock;
    (TCBManajer_tcbStock = TCBManajer_tcbStock->next);
    (var4->prio = var3);
    (var4->act = true);
    (var4->md = var2);
    (var4->next = NULL);
    (var4->lp = 0);
    (var4->obj = NULL);
    (var4->iHitStop = 0);
    (var4->wFlag = 0);
    TCB * var5;
    for ((var5 = TCBManajer_tcbHead); ((var5->next != NULL) && (var5->next->prio <= var3)); (var5 = var5->next)) {
        {
        }
    }
    (var4->next = var5->next);
    (var5->next = var4);
    return var4;
}

/* completo: 0 TODO */
bool TCBMan_2_cardlistData(TCBMan_2 *self, GlobalWork * var1, const char * var2) {
    bool var7 = true;
    (TCBManajer_iCardCountSv = 0);
    bool var6;
    {
    bool var10001;
    const char * * var10;
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (var10 = Str_split(var2, "\r\n"));
    int32_t var3 = 1;
    while (true) {
        {
        (var6 = var7);
        {
            J2CExFrame j2c_tf2;
            static const int32_t j2c_tc2[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
            if (setjmp(j2c_tf2.jb) == 0) {
                if ((var3 >= J2C_ALEN(var10))) {
                    {
                    bool j2c_return_3 = var6;
                    J2C_ex_pop(&j2c_tf2);
                    return j2c_return_3;
                    }
                }
                const char * * var11 = Str_split(var10[var3], ",");
                int32_t var5 = ((int32_t)(J2C_parseIntRadix((const char *)(var11[0]), (int32_t)(10))));
                int32_t var4 = ((int32_t)(J2C_parseIntRadix((const char *)(var11[1]), (int32_t)(10))));
                (TCBManajer_bCardVersionSv[TCBManajer_iCardCountSv] = ((int8_t)(var5)));
                (TCBManajer_bCardNoSv[TCBManajer_iCardCountSv] = ((int8_t)(var4)));
                (++TCBManajer_iCardCountSv);
                J2C_ex_pop(&j2c_tf2);
            } else {
                void *j2c_te2 = j2c_tf2.exc;
                if (J2C_ex_is(j2c_te2, J2C_EX_Exception)) {
                    void * var8 = j2c_te2;
                    (void)var8;
                    (var10001 = false);
                    break;
                }
            }
        }
        (++var3);
        }
    }
    }
    J2C_BRK_1:;
    (var6 = false);
    return var6;
}

/* completo: 0 TODO */
bool TCBMan_2_charlistData(TCBMan_2 *self, GlobalWork * var1, const char * var2) {
    bool var7 = true;
    (TCBManajer_iCharCountSv = 0);
    bool var6;
    {
    bool var10001;
    const char * * var10;
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (var10 = Str_split(var2, "\r\n"));
    int32_t var3 = 1;
    while (true) {
        {
        (var6 = var7);
        {
            J2CExFrame j2c_tf2;
            static const int32_t j2c_tc2[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
            if (setjmp(j2c_tf2.jb) == 0) {
                if ((var3 >= J2C_ALEN(var10))) {
                    {
                    bool j2c_return_3 = var6;
                    J2C_ex_pop(&j2c_tf2);
                    return j2c_return_3;
                    }
                }
                const char * * var11 = Str_split(var10[var3], ",");
                int32_t var5 = ((int32_t)(J2C_parseIntRadix((const char *)(var11[0]), (int32_t)(10))));
                int32_t var4 = ((int32_t)(J2C_parseIntRadix((const char *)(var11[1]), (int32_t)(10))));
                (TCBManajer_bCharVersionSv[TCBManajer_iCharCountSv] = ((int8_t)(var5)));
                (TCBManajer_bCharNoSv[TCBManajer_iCharCountSv] = ((int8_t)(var4)));
                (++TCBManajer_iCharCountSv);
                J2C_ex_pop(&j2c_tf2);
            } else {
                void *j2c_te2 = j2c_tf2.exc;
                if (J2C_ex_is(j2c_te2, J2C_EX_Exception)) {
                    void * var8 = j2c_te2;
                    (void)var8;
                    (var10001 = false);
                    break;
                }
            }
        }
        (++var3);
        }
    }
    }
    J2C_BRK_1:;
    (var6 = false);
    return var6;
}

/* completo: 0 TODO */
bool TCBMan_2_checkNewsDate(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3) {
    bool var4 = NewsData_checkDate(self->newsdata[var2], var3);
    if (var4) {
        {
        TCBMan_2_DL_SetURL(self, var1, NewsData_getDataURL(self->newsdata[var2]));
        }
    }
    return var4;
}

/* completo: 0 TODO */
int64_t TCBMan_2_genrand_int32(TCBMan_2 *self, GlobalWork * var1) {
    int64_t * var6 = J2C_ARRLIT(int64_t, 2, 0LL, 2567483615LL);
    int32_t var2;
    int64_t var4;
    int64_t * var7;
    if ((TCBManajer_mti >= 624)) {
        {
        if ((TCBManajer_mti == 625)) {
            {
            TCBMan_2_init_genrand(self, var1, 5489LL);
            }
        }
        (var2 = 0);
        while (true) {
            {
            int32_t var3 = var2;
            if ((var2 >= 227)) {
                {
                while ((var3 < 623)) {
                    {
                    (var4 = ((TCBManajer_mt[var3] & 2147483648LL) | (TCBManajer_mt[(var3 + 1)] & 2147483647LL)));
                    (var7 = TCBManajer_mt);
                    (var7[var3] = (((var4 >> 1) ^ var7[(var3 - 227)]) ^ var6[(((int32_t)(var4)) & 1)]));
                    (++var3);
                    }
                }
                (var4 = ((TCBManajer_mt[623] & 2147483648LL) | (TCBManajer_mt[0] & 2147483647LL)));
                (TCBManajer_mt[623] = (((var4 >> 1) ^ TCBManajer_mt[396]) ^ var6[(((int32_t)(var4)) & 1)]));
                (TCBManajer_mti = 0);
                break;
                }
            }
            (var4 = ((TCBManajer_mt[var2] & 2147483648LL) | (TCBManajer_mt[(var2 + 1)] & 2147483647LL)));
            (var7 = TCBManajer_mt);
            (var7[var2] = (((var4 >> 1) ^ var7[(var2 + 397)]) ^ var6[(((int32_t)(var4)) & 1)]));
            (++var2);
            }
        }
        }
    }
    (var7 = TCBManajer_mt);
    (var2 = (TCBManajer_mti++));
    (var4 = var7[var2]);
    (var4 ^= (var4 >> 11));
    (var4 ^= ((var4 << 7) & 2636928640LL));
    (var4 ^= ((var4 << 15) & 4022730752LL));
    return (var4 ^ (var4 >> 18));
}

/* completo: 0 TODO */
int32_t TCBMan_2_getAngleKey(TCBMan_2 *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4, int32_t var5) {
    int8_t var6 = 0;
    (var2 = (((int32_t)(((atan2(((double)((var3 - var5))), ((double)((var2 - var4)))) * 180.0) / 3.141592653589793))) + 90));
    (var4 = var2);
    if ((var2 < 0)) {
        {
        (var4 = (var2 + 360));
        }
    }
    int8_t var7 = var6;
    if ((var4 > 22)) {
        {
        (var7 = var6);
        if ((var4 < 157)) {
            {
            (var7 = 8);
            }
        }
        }
    }
    (var2 = var7);
    if ((var4 > 112)) {
        {
        (var2 = var7);
        if ((var4 < 247)) {
            {
            (var2 = (var7 | 2));
            }
        }
        }
    }
    (var3 = var2);
    if ((var4 > 202)) {
        {
        (var3 = var2);
        if ((var4 < 337)) {
            {
            (var3 = (var2 | 4));
            }
        }
        }
    }
    if ((var4 <= 292)) {
        {
        (var2 = var3);
        if ((var4 >= 67)) {
            {
            return var2;
            }
        }
        }
    }
    (var2 = (var3 | 1));
    return var2;
}

/* completo: 0 TODO */
int32_t TCBMan_2_getNewsCount(TCBMan_2 *self, GlobalWork * var1) {
    int32_t var2;
    if ((self->newsdata == NULL)) {
        {
        (var2 = 0);
        }
    } else {
        {
        (var2 = self->newsDataCount);
        }
    }
    return var2;
}

/* completo: 0 TODO */
const char * TCBMan_2_gub(TCBMan_2 *self, int32_t var1) {
    return "utf-8";
}

/* completo: 0 TODO */
void TCBMan_2_init_by_array(TCBMan_2 *self, GlobalWork * var1, int32_t var2) {
    TCBMan_2_init_genrand(self, var1, 19650218LL);
    int32_t var3;
    if ((624 > var2)) {
        {
        (var3 = 624);
        }
    } else {
        {
        (var3 = var2);
        }
    }
    int32_t var4 = 0;
    int8_t var6 = 1;
    int32_t var5 = var3;
    int64_t * var8;
    for ((var3 = var6); (var5 != 0); (--var5)) {
        {
        (var8 = TCBManajer_mt);
        (var8[var3] = (((var8[var3] ^ ((TCBManajer_mt[(var3 - 1)] ^ (TCBManajer_mt[(var3 - 1)] >> 30)) * 1664525LL)) + TCBManajer_InitMtiKey[var4]) + ((int64_t)(var4))));
        (var8 = TCBManajer_mt);
        (var8[var3] &= 4294967295LL);
        int32_t var7 = (var3 + 1);
        int32_t var10 = (var4 + 1);
        (var3 = var7);
        if ((var7 >= 624)) {
            {
            (TCBManajer_mt[0] = TCBManajer_mt[623]);
            (var3 = 1);
            }
        }
        (var4 = var10);
        if ((var10 >= var2)) {
            {
            (var4 = 0);
            }
        }
        }
    }
    int16_t var9 = 623;
    (var2 = var3);
    for ((var3 = var9); (var3 != 0); (--var3)) {
        {
        (var8 = TCBManajer_mt);
        (var8[var2] = ((var8[var2] ^ ((TCBManajer_mt[(var2 - 1)] ^ (TCBManajer_mt[(var2 - 1)] >> 30)) * 1566083941LL)) - ((int64_t)(var2))));
        (var8 = TCBManajer_mt);
        (var8[var2] &= 4294967295LL);
        (var4 = (var2 + 1));
        (var2 = var4);
        if ((var4 >= 624)) {
            {
            (TCBManajer_mt[0] = TCBManajer_mt[623]);
            (var2 = 1);
            }
        }
        }
    }
    (TCBManajer_mt[0] = 2147483648LL);
}

/* completo: 0 TODO */
void TCBMan_2_init_genrand(TCBMan_2 *self, GlobalWork * var1, int64_t var2) {
    (TCBManajer_mt[0] = ((-1LL) & var2));
    for ((TCBManajer_mti = 1); (TCBManajer_mti < 624); (++TCBManajer_mti)) {
        {
        (TCBManajer_mt[TCBManajer_mti] = ((1812433253LL * (TCBManajer_mt[(TCBManajer_mti - 1)] ^ (TCBManajer_mt[(TCBManajer_mti - 1)] >> 30))) + ((int64_t)(TCBManajer_mti))));
        int32_t var4 = TCBManajer_mti;
        int64_t * var5 = TCBManajer_mt;
        (var5[var4] &= 4294967295LL);
        }
    }
}

/* completo: 0 TODO */
int32_t TCBMan_2_isMission(TCBMan_2 *self, GlobalWork * var1) {
    return TCBManajer_iMissionClear;
}

/* completo: 0 TODO */
bool TCBMan_2_newsData(TCBMan_2 *self, GlobalWork * var1, int8_t * var2, int32_t var3) {
    bool var4 = false;
    (TCBManajer_iCharCountSv = 0);
    (self->newsdata = NULL);
    bool var10001;
    const char * * var11;
    /* J2C_REVIEW: try/catch aproximado */
    const char * var9 = Str_fromBytes(var2);
    (var11 = Str_split(var9, "\r\n"));
    (self->newsdata = J2C_NEWARR(NewsData *, J2C_ALEN(var11)));
    J2C_TODO("try/catch não traduzido", "Throwable");
    (var3 = 0);
    while (true) {
        {
        {
        NewsData * var5;
        NewsData * * var10;
        /* J2C_REVIEW: try/catch aproximado */
        if ((var3 >= J2C_ALEN(var11))) {
            {
            break;
            }
        }
        if ((!Str_startsWith(var11[var3], "http"))) {
            {
            goto J2C_BRK_1;
            }
        }
        (var10 = self->newsdata);
        (var5 = NewsData_new(var11[var3]));
        J2C_TODO("try/catch não traduzido", "Throwable");
        (var10[var3] = var5);
        /* J2C_REVIEW: try/catch aproximado */
        (++self->newsDataCount);
        J2C_TODO("try/catch não traduzido", "Throwable");
        }
        J2C_BRK_1:;
        (++var3);
        }
    }
    (var4 = true);
    return var4;
}

/* completo: 0 TODO */
bool TCBMan_2_pack_unpack(TCBMan_2 *self, GlobalWork * var1, int8_t * var2, int32_t var3, int32_t var4, int32_t var5) {
    bool var12;
    if ((var2 == NULL)) {
        {
        (var12 = false);
        }
    } else {
        {
        int32_t var6 = ((var2[0] & 255) + ((var2[1] & 255) << 8));
        (var3 = 0);
        while (true) {
            {
            if ((var3 >= var6)) {
                {
                (var12 = true);
                break;
                }
            }
            int32_t var11 = ((var3 << 4) + 2);
            int32_t var7 = ((((var2[(var11 + 4)] & 255) + ((var2[(var11 + 5)] & 255) << 8)) + ((var2[(var11 + 6)] & 255) << 16)) + ((var2[(var11 + 7)] & 255) << 24));
            int8_t var10 = var2[var11];
            int8_t var8 = var2[(var11 + 1)];
            int8_t var9 = var2[(var11 + 2)];
            int32_t var13 = ((((((var6 << 4) + 2) + ((var2[(var11 + 3)] & 255) << 24)) + (var10 & 255)) + ((var8 & 255) << 8)) + ((var9 & 255) << 16));
            switch (var4) {
            case 0:
                switch (var3) {
                case 0:
                    Utility_deleteFile(var1->context, J2C_concat(J2C_concat(self->strDataFolder2[6], Utility_InttoString(2, var5)), ".pac"));
                    if ((!Utility_writeDataFile__2(J2C_concat(J2C_concat(self->strDataFolder2[6], Utility_InttoString(2, var5)), ".pac"), var2, var13, var7, 0, false))) {
                        {
                        (var12 = false);
                        return var12;
                        }
                    }
                    goto J2C_BRK_1;
                case 1:
                    Utility_deleteFile(var1->context, J2C_concat(J2C_concat(self->strDataFolder2[7], Utility_InttoString(2, var5)), ".pac"));
                    if ((!Utility_writeDataFile__2(J2C_concat(J2C_concat(self->strDataFolder2[7], Utility_InttoString(2, var5)), ".pac"), var2, var13, var7, 0, false))) {
                        {
                        (var12 = false);
                        return var12;
                        }
                    }
                    goto J2C_BRK_1;
                case 2:
                    Utility_deleteFile(var1->context, J2C_concat(J2C_concat(self->strDataFolder2[8], Utility_InttoString(42, var5)), ".pac"));
                    if ((!Utility_writeDataFile__2(J2C_concat(J2C_concat(self->strDataFolder2[8], Utility_InttoString(4, var5)), ".pac"), var2, var13, var7, 0, false))) {
                        {
                        (var12 = false);
                        return var12;
                        }
                    }
                default:
                    goto J2C_BRK_1;
                }
            case 1:
                ;
                int32_t var14 = (((var5 * var6) + 1) + var3);
                Utility_deleteFile(var1->context, J2C_concat(J2C_concat(self->strDataFolder2[16], Utility_InttoString(3, var14)), ".pac"));
                if ((!Utility_writeDataFile__2(J2C_concat(J2C_concat(self->strDataFolder2[16], Utility_InttoString(3, var14)), ".pac"), var2, var13, var7, 0, false))) {
                    {
                    (var12 = false);
                    return var12;
                    }
                }
                TCBMan_2_SetCardVersion(self, var1, var14, TCBManajer_bCardVersionSv[0]);
            }
            J2C_BRK_1:;
            (++var3);
            }
        }
        }
    }
    return var12;
}

/* completo: 0 TODO */
void TCBMan_2_resumeBGM(TCBMan_2 *self, GlobalWork * var1) {
    TCBManajer_PlayBGM(self, var1, TCBManajer_iPlayBGMNo, TCBManajer_bBGMPlayLoop);
}

/* completo: 0 TODO */
int64_t TCBMan_2_sqrt2(TCBMan_2 *self, int64_t var1) {
    int64_t var3 = 0LL;
    if ((var1 == 0LL)) {
        {
        (var1 = var3);
        }
    } else {
        {
        (var3 = var1);
        while (true) {
            {
            if ((var3 == 0LL)) {
                {
                (var1 = var3);
                break;
                }
            }
            int64_t var5 = (((var1 / var3) + var3) >> 1);
            if ((var5 >= var3)) {
                {
                (var1 = var3);
                break;
                }
            }
            (var3 = var5);
            }
        }
        }
    }
    return var1;
}

/* completo: 0 TODO */
void TCBMan_2_suspendBGM(TCBMan_2 *self) {
    SoundEffect_stopBgm(SoundEffect_getInstance());
}

