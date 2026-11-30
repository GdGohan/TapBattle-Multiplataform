const char * TCBManajer_GetString(TCBManajer *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4) {
    int32_t var6 = 0;
    int32_t var7 = 0;
    const char * var11 = NULL;
    switch (var2) {
    case 0:
        for ((var6 = 0); (var6 < var4); (++var6)) {
            {
            (var7 += ((((self->pGameData->piGameData[((self->pGameData->piGameDataPos[var3] + (self->pGameData->piGameDataXSize[var3] * 0)) + var7)] & 255) << 8) | (self->pGameData->piGameData[(((self->pGameData->piGameDataPos[var3] + (self->pGameData->piGameDataXSize[var3] * 0)) + var7) + 1)] & 255)) + 2));
            }
        }
        (var6 = (((self->pGameData->piGameData[((self->pGameData->piGameDataPos[var3] + (self->pGameData->piGameDataXSize[var3] * 0)) + var7)] & 255) << 8) | (self->pGameData->piGameData[(((self->pGameData->piGameDataPos[var3] + (self->pGameData->piGameDataXSize[var3] * 0)) + var7) + 1)] & 255)));
        (var4 = (var7 + 2));
        break;
    case 1:
        for ((var7 = 0); (var7 < var4); (++var7)) {
            {
            (var6 += ((((self->pTextData->piGameData[((self->pTextData->piGameDataPos[var3] + (self->pTextData->piGameDataXSize[var3] * 0)) + var6)] & 255) << 8) | (self->pTextData->piGameData[(((self->pTextData->piGameDataPos[var3] + (self->pTextData->piGameDataXSize[var3] * 0)) + var6) + 1)] & 255)) + 2));
            }
        }
        (var4 = (((self->pTextData->piGameData[((self->pTextData->piGameDataPos[var3] + (self->pTextData->piGameDataXSize[var3] * 0)) + var6)] & 255) << 8) | (self->pTextData->piGameData[(((self->pTextData->piGameDataPos[var3] + (self->pTextData->piGameDataXSize[var3] * 0)) + var6) + 1)] & 255)));
        (var7 = (var6 + 2));
        (var6 = var4);
        (var4 = var7);
        break;
    default:
        (var11 = NULL);
        return var11;
    }
    if ((var6 <= 0)) {
        {
        (var11 = NULL);
        }
    } else {
        {
        int8_t * var9 = J2C_NEWARR(int8_t, var6);
        for ((var7 = 0); (var7 < var6); (++var4)) {
            {
            int8_t var5 = 0;
            switch (var2) {
            case 0:
                (var5 = ((int8_t)(self->pGameData->piGameData[((self->pGameData->piGameDataPos[var3] + (self->pGameData->piGameDataXSize[var3] * 0)) + var4)])));
                break;
            case 1:
                (var5 = ((int8_t)(self->pTextData->piGameData[((self->pTextData->piGameDataPos[var3] + (self->pTextData->piGameDataXSize[var3] * 0)) + var4)])));
            }
            (var9[var7] = var5);
            (++var7);
            }
        }
        (var11 = "");
        const char * var8 = NULL;
        /* J2C_REVIEW: try/catch aproximado */
        (var8 = J2C_sjisToUtf8(var9, 0, 0x7FFFFFFF));
        J2C_TODO("try/catch não traduzido", "Throwable");
        (var11 = var8);
        }
    }
    return var11;
}
