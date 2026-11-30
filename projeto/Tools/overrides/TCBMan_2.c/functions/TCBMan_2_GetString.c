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
