void TCBManajer_SetString(TCBManajer *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4, int32_t var5, int32_t var6, int32_t var7, int32_t var8, int32_t var9, int32_t var10, int32_t var11, int32_t var12, int32_t var13) {
    /* J2C_REVIEW: try/catch aproximado */
    TCBManajer_waitWhileChrLoading();
    bool var48 = false;
    int8_t var24 = 0;
    int8_t var18 = 0;
    int32_t var16 = 0;
    int32_t var15 = 0;
    int8_t var23 = 0;
    int8_t var30 = 0;
    int8_t var40 = 0;
    int32_t var17 = 0;
    int32_t var20 = 0;
    int32_t var22 = 0;
    int32_t var21 = var10;
    int32_t var29 = 255;
    int32_t var27 = 255;
    int32_t var26 = 255;
    int32_t var19 = 0;
    int32_t var55;
    switch (var5) {
    case 0:
        for ((var16 = 0); (var16 < var7); (++var16)) {
            {
            (var15 += ((((self->pGameData->piGameData[((self->pGameData->piGameDataPos[var6] + (self->pGameData->piGameDataXSize[var6] * 0)) + var15)] & 255) << 8) | (self->pGameData->piGameData[(((self->pGameData->piGameDataPos[var6] + (self->pGameData->piGameDataXSize[var6] * 0)) + var15) + 1)] & 255)) + 2));
            }
        }
        (var55 = (((self->pGameData->piGameData[((self->pGameData->piGameDataPos[var6] + (self->pGameData->piGameDataXSize[var6] * 0)) + var15)] & 255) << 8) | (self->pGameData->piGameData[(((self->pGameData->piGameDataPos[var6] + (self->pGameData->piGameDataXSize[var6] * 0)) + var15) + 1)] & 255)));
        (var7 = (var15 + 2));
        break;
    case 1:
        (var15 = 0);
        for ((var16 = var24); (var15 < var7); (++var15)) {
            {
            (var16 += ((((self->ChrGameData[(var2 + 6)]->piGameData[((self->ChrGameData[(var2 + 6)]->piGameDataPos[var6] + (self->ChrGameData[(var2 + 6)]->piGameDataXSize[var6] * 0)) + var16)] & 255) << 8) | (self->ChrGameData[(var2 + 6)]->piGameData[(((self->ChrGameData[(var2 + 6)]->piGameDataPos[var6] + (self->ChrGameData[(var2 + 6)]->piGameDataXSize[var6] * 0)) + var16) + 1)] & 255)) + 2));
            }
        }
        (var55 = (((self->ChrGameData[(var2 + 6)]->piGameData[((self->ChrGameData[(var2 + 6)]->piGameDataPos[var6] + (self->ChrGameData[(var2 + 6)]->piGameDataXSize[var6] * 0)) + var16)] & 255) << 8) | (self->ChrGameData[(var2 + 6)]->piGameData[(((self->ChrGameData[(var2 + 6)]->piGameDataPos[var6] + (self->ChrGameData[(var2 + 6)]->piGameDataXSize[var6] * 0)) + var16) + 1)] & 255)));
        (var7 = (var16 + 2));
        break;
    case 2:
        (var15 = 0);
        for ((var16 = var18); (var15 < var7); (++var15)) {
            {
            (var16 += ((((self->pTextData->piGameData[((self->pTextData->piGameDataPos[var6] + (self->pTextData->piGameDataXSize[var6] * 0)) + var16)] & 255) << 8) | (self->pTextData->piGameData[(((self->pTextData->piGameDataPos[var6] + (self->pTextData->piGameDataXSize[var6] * 0)) + var16) + 1)] & 255)) + 2));
            }
        }
        (var55 = (((self->pTextData->piGameData[((self->pTextData->piGameDataPos[var6] + (self->pTextData->piGameDataXSize[var6] * 0)) + var16)] & 255) << 8) | (self->pTextData->piGameData[(((self->pTextData->piGameDataPos[var6] + (self->pTextData->piGameDataXSize[var6] * 0)) + var16) + 1)] & 255)));
        (var7 = (var16 + 2));
        break;
    case 3:
        for ((var15 = 0); (var15 < var7); (++var15)) {
            {
            (var16 += ((((self->ChrGameData[(var2 + 3)]->piGameData[((self->ChrGameData[(var2 + 3)]->piGameDataPos[var6] + (self->ChrGameData[(var2 + 3)]->piGameDataXSize[var6] * 0)) + var16)] & 255) << 8) | (self->ChrGameData[(var2 + 3)]->piGameData[(((self->ChrGameData[(var2 + 3)]->piGameDataPos[var6] + (self->ChrGameData[(var2 + 3)]->piGameDataXSize[var6] * 0)) + var16) + 1)] & 255)) + 2));
            }
        }
        (var55 = (((self->ChrGameData[(var2 + 3)]->piGameData[((self->ChrGameData[(var2 + 3)]->piGameDataPos[var6] + (self->ChrGameData[(var2 + 3)]->piGameDataXSize[var6] * 0)) + var16)] & 255) << 8) | (self->ChrGameData[(var2 + 3)]->piGameData[(((self->ChrGameData[(var2 + 3)]->piGameDataPos[var6] + (self->ChrGameData[(var2 + 3)]->piGameDataXSize[var6] * 0)) + var16) + 1)] & 255)));
        (var7 = (var16 + 2));
        break;
    default:
        return;
    }
    if ((var55 > 0)) {
        {
        int8_t * var50 = J2C_NEWARR(int8_t, (var55 + 20));
        if (var50 == NULL) return;   /* sem memoria: pula o texto (ap_oom_report ja registrou) em vez de escrever em NULL */
        int32_t var39 = 0;
        int32_t var41 = var11;
        int32_t var38 = var7;
        int32_t var35;
        const char * var49 = NULL;
        for ((var15 = var23); (var39 < var55); (var41 = var35)) {
            {
            int8_t var14 = 0;
            switch (var5) {
            case 0:
                (var14 = ((int8_t)(self->pGameData->piGameData[((self->pGameData->piGameDataPos[var6] + (self->pGameData->piGameDataXSize[var6] * 0)) + var38)])));
                break;
            case 1:
                /* J2C_REVIEW: try/catch aproximado */
                (var14 = ((int8_t)(self->ChrGameData[(var2 + 6)]->piGameData[((self->ChrGameData[(var2 + 6)]->piGameDataPos[var6] + (self->ChrGameData[(var2 + 6)]->piGameDataXSize[var6] * 0)) + var38)])));
                J2C_TODO("try/catch não traduzido", "Throwable");
                break;
            case 2:
                (var14 = ((int8_t)(self->pTextData->piGameData[((self->pTextData->piGameDataPos[var6] + (self->pTextData->piGameDataXSize[var6] * 0)) + var38)])));
                break;
            case 3:
                /* J2C_REVIEW: try/catch aproximado */
                (var14 = ((int8_t)(self->ChrGameData[(var2 + 3)]->piGameData[((self->ChrGameData[(var2 + 3)]->piGameDataPos[var6] + (self->ChrGameData[(var2 + 3)]->piGameDataXSize[var6] * 0)) + var38)])));
                J2C_TODO("try/catch não traduzido", "Throwable");
            }
            int32_t var25;
            int32_t var34;
            int32_t var42;
            int32_t var43;
            int32_t var44;
            int8_t var45;
            int32_t var46;
            bool var47;
            int32_t var58;
            if ((var30 == 0)) {
                {
                if (((var14 == 95) && (!var48))) {
                    {
                    (var49 = TCBManajer_decodeWithFallback(var50));
                    (var58 = var21);
                    (var42 = var29);
                    (var44 = var27);
                    (var43 = var26);
                    (var24 = var30);
                    (var45 = var40);
                    (var25 = var22);
                    (var34 = var17);
                    (var46 = var20);
                    (var47 = var48);
                    (var7 = var15);
                    (var11 = var19);
                    (var35 = var41);
                    if ((Str_len(var49) > 0)) {
                        {
                        TCBManajer_DrawText(self, var1, var4, var8, var9, var49, var21, var41, var12, var29, var27, var26, var13);
                        (var35 = ((var41 + var12) + 2));
                        (var58 = var10);
                        (var11 = 0);
                        for ((var7 = 0); (var7 < var15); (++var7)) {
                            {
                            (var50[var7] = 0);
                            }
                        }
                        (var7 = 0);
                        (var47 = var48);
                        (var46 = var20);
                        (var34 = var17);
                        (var25 = var22);
                        (var45 = var40);
                        (var24 = var30);
                        (var43 = var26);
                        (var44 = var27);
                        (var42 = var29);
                        }
                    }
                    }
                } else if (((var14 == 35) && (!var48))) {
                    {
                    (var24 = 1);
                    (var58 = var21);
                    (var42 = var29);
                    (var44 = var27);
                    (var43 = var26);
                    (var45 = var40);
                    (var25 = var22);
                    (var34 = var17);
                    (var46 = var20);
                    (var47 = var48);
                    (var7 = var15);
                    (var11 = var19);
                    (var35 = var41);
                    }
                } else {
                    {
                    (var11 = (var19 + (var12 >> 1)));
                    (var50[var15] = var14);
                    (var7 = (var15 + 1));
                    if ((!var48)) {
                        {
                        (var47 = TCBManajer_Check2Byte(self, (var14 & 255)));
                        (var58 = var21);
                        (var42 = var29);
                        (var44 = var27);
                        (var43 = var26);
                        (var24 = var30);
                        (var45 = var40);
                        (var25 = var22);
                        (var34 = var17);
                        (var46 = var20);
                        (var35 = var41);
                        }
                    } else {
                        {
                        (var47 = false);
                        (var58 = var21);
                        (var42 = var29);
                        (var44 = var27);
                        (var43 = var26);
                        (var24 = var30);
                        (var45 = var40);
                        (var25 = var22);
                        (var34 = var17);
                        (var46 = var20);
                        (var35 = var41);
                        }
                    }
                    }
                }
                }
            } else if ((var30 == 1)) {
                {
                (var45 = var14);
                (var25 = 1);
                (var34 = 0);
                (var24 = 2);
                (var58 = var21);
                (var42 = var29);
                (var44 = var27);
                (var43 = var26);
                (var46 = var20);
                (var47 = var48);
                (var7 = var15);
                (var11 = var19);
                (var35 = var41);
                }
            } else {
                {
                (var58 = var21);
                (var42 = var29);
                (var44 = var27);
                (var43 = var26);
                (var24 = var30);
                (var45 = var40);
                (var25 = var22);
                (var34 = var17);
                (var46 = var20);
                (var47 = var48);
                (var7 = var15);
                (var11 = var19);
                (var35 = var41);
                if ((var30 == 2)) {
                    {
                    {
                    (var16 = var22);
                    int32_t var28 = var17;
                    if ((var14 >= 48)) {
                        {
                        (var16 = var22);
                        (var28 = var17);
                        if ((var14 <= 57)) {
                            {
                            (var28 = ((var17 * 10) + (var14 - 48)));
                            if ((var22 <= 0)) {
                                {
                                (var16 = 1);
                                }
                            } else {
                                {
                                (var16 = (var22 * 10));
                                }
                            }
                            }
                        }
                        }
                    }
                    if (((var14 >= 48) && (var14 <= 57))) {
                        {
                        (var58 = var21);
                        (var42 = var29);
                        (var44 = var27);
                        (var43 = var26);
                        (var24 = var30);
                        (var45 = var40);
                        (var25 = var16);
                        (var34 = var28);
                        (var46 = var20);
                        (var47 = var48);
                        (var7 = var15);
                        (var11 = var19);
                        (var35 = var41);
                        if ((var39 != (var55 - 1))) {
                            {
                            goto J2C_BRK_1;
                            }
                        }
                        }
                    }
                    int32_t var31;
                    int32_t var32;
                    int32_t var33;
                    int32_t var36;
                    int32_t var37;
                    int32_t var59;
                    if ((var40 == 99)) {
                        {
                        (var49 = TCBManajer_decodeWithFallback(var50));
                        (var37 = var21);
                        (var17 = var15);
                        (var36 = var19);
                        if ((Str_len(var49) > 0)) {
                            {
                            TCBManajer_DrawText(self, var1, var4, var8, var9, var49, var21, var41, var12, var29, var27, var26, var13);
                            (var37 = (var21 + var19));
                            (var36 = 0);
                            for ((var7 = 0); (var7 < var15); (++var7)) {
                                {
                                (var50[var7] = 0);
                                }
                            }
                            (var17 = 0);
                            }
                        }
                        (var33 = self->TextColor[((var28 * 3) + 0)]);
                        (var32 = self->TextColor[((var28 * 3) + 1)]);
                        (var31 = self->TextColor[((var28 * 3) + 2)]);
                        (var22 = var20);
                        (var59 = var16);
                        }
                    } else {
                        {
                        (var37 = var21);
                        (var33 = var29);
                        (var32 = var27);
                        (var31 = var26);
                        (var59 = var16);
                        (var22 = var20);
                        (var17 = var15);
                        (var36 = var19);
                        if ((var40 == 97)) {
                            {
                            (var7 = TCBManajer_GetCardLevel(self, var1, var3));
                            (var11 = var7);
                            if ((var7 < 0)) {
                                {
                                (var11 = 0);
                                }
                            }
                            if ((var28 == 1)) {
                                {
                                (var7 = TCBManajer_GetCardLevel(self, var1, var3));
                                }
                            } else if ((var28 == 2)) {
                                {
                                (var7 = ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(var3 + 170)] + (self->pGameData->piGameDataXSize[(var3 + 170)] * 48)) + (var11 * 2)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(var3 + 170)] + (self->pGameData->piGameDataXSize[(var3 + 170)] * 48)) + (var11 * 2))] & 255)))));
                                }
                            } else if ((var28 == 3)) {
                                {
                                (var7 = ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(var3 + 170)] + (self->pGameData->piGameDataXSize[(var3 + 170)] * 50)) + (var11 * 2)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(var3 + 170)] + (self->pGameData->piGameDataXSize[(var3 + 170)] * 50)) + (var11 * 2))] & 255)))));
                                }
                            } else {
                                {
                                (var7 = var20);
                                if ((var28 == 4)) {
                                    {
                                    (var7 = ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(var3 + 170)] + (self->pGameData->piGameDataXSize[(var3 + 170)] * 52)) + (var11 * 2)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(var3 + 170)] + (self->pGameData->piGameDataXSize[(var3 + 170)] * 52)) + (var11 * 2))] & 255)))));
                                    }
                                }
                                }
                            }
                            if (((var28 == 1) && (var7 < 0))) {
                                {
                                (var50[var15] = 45);
                                (var11 = (var15 + 1));
                                (var50[var11] = 45);
                                (++var11);
                                (var50[var11] = 45);
                                (var17 = (var11 + 1));
                                (var37 = var21);
                                (var33 = var29);
                                (var32 = var27);
                                (var31 = var26);
                                (var59 = var16);
                                (var22 = var7);
                                (var36 = var19);
                                }
                            } else {
                                {
                                (var11 = 100000);
                                bool var57 = false;
                                while (true) {
                                    {
                                    (var37 = var21);
                                    (var33 = var29);
                                    (var32 = var27);
                                    (var31 = var26);
                                    (var59 = var11);
                                    (var22 = var7);
                                    (var17 = var15);
                                    (var36 = var19);
                                    if ((var11 <= 0)) {
                                        {
                                        break;
                                        }
                                    }
                                    {
                                    (var20 = (var7 / var11));
                                    if (((var20 == 0) && (!var57))) {
                                        {
                                        (var17 = var15);
                                        if ((var11 != 1)) {
                                            {
                                            goto J2C_BRK_2;
                                            }
                                        }
                                        }
                                    }
                                    (var57 = true);
                                    (var50[var15] = ((int8_t)((var20 + 48))));
                                    (var17 = (var15 + 1));
                                    }
                                    J2C_BRK_2:;
                                    (var7 %= var11);
                                    (var11 /= 10);
                                    (var15 = var17);
                                    }
                                }
                                }
                            }
                            }
                        }
                        }
                    }
                    int8_t var56 = 0;
                    if ((var14 >= 48)) {
                        {
                        (var58 = var37);
                        (var42 = var33);
                        (var44 = var32);
                        (var43 = var31);
                        (var24 = var56);
                        (var45 = var40);
                        (var25 = var59);
                        (var34 = var28);
                        (var46 = var22);
                        (var47 = var48);
                        (var7 = var17);
                        (var11 = var36);
                        (var35 = var41);
                        if ((var14 <= 57)) {
                            {
                            goto J2C_BRK_1;
                            }
                        }
                        }
                    }
                    if ((var14 != 95)) {
                        {
                        (var16 = (var36 + (var12 >> 1)));
                        (var50[var17] = var14);
                        (++var17);
                        (var58 = var37);
                        (var42 = var33);
                        (var44 = var32);
                        (var43 = var31);
                        (var24 = var56);
                        (var45 = var40);
                        (var25 = var59);
                        (var34 = var28);
                        (var46 = var22);
                        (var47 = var48);
                        (var7 = var17);
                        (var11 = var16);
                        (var35 = var41);
                        if ((!var48)) {
                            {
                            (var47 = TCBManajer_Check2Byte(self, (var14 & 255)));
                            (var58 = var37);
                            (var42 = var33);
                            (var44 = var32);
                            (var43 = var31);
                            (var24 = var56);
                            (var45 = var40);
                            (var25 = var59);
                            (var34 = var28);
                            (var46 = var22);
                            (var7 = var17);
                            (var11 = var16);
                            (var35 = var41);
                            }
                        }
                        }
                    } else {
                        {
                        (var49 = TCBManajer_decodeWithFallback(var50));
                        if ((Str_len(var49) > 0)) {
                            {
                            TCBManajer_DrawText(self, var1, var4, var8, var9, var49, var37, var41, var12, var33, var32, var31, var13);
                            }
                        }
                        (var35 = ((var41 + var12) + 2));
                        (var58 = var10);
                        (var11 = 0);
                        for ((var7 = 0); (var7 < var17); (++var7)) {
                            {
                            (var50[var7] = 0);
                            }
                        }
                        (var7 = 0);
                        (var42 = var33);
                        (var44 = var32);
                        (var43 = var31);
                        (var24 = var56);
                        (var45 = var40);
                        (var25 = var59);
                        (var34 = var28);
                        (var46 = var22);
                        (var47 = var48);
                        }
                    }
                    }
                    J2C_BRK_1:;
                    }
                }
                }
            }
            (++var39);
            (++var38);
            (var21 = var58);
            (var29 = var42);
            (var27 = var44);
            (var26 = var43);
            (var30 = var24);
            (var40 = var45);
            (var22 = var25);
            (var17 = var34);
            (var20 = var46);
            (var48 = var47);
            (var15 = var7);
            (var19 = var11);
            }
        }
        if ((var15 > 0)) {
            {
            (var49 = TCBManajer_decodeWithFallback(var50));
            TCBManajer_DrawText(self, var1, var4, var8, var9, var49, var21, var41, var12, var29, var27, var26, var13);
            }
        }
        }
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}
