void TCBManajer_SpriteSet(TCBManajer *self, ObjReq * var1, int32_t var2) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            TCBManajer_waitWhileChrLoading();
            if (((var1->acttype & 1044480) == 0)) {
                {
                int32_t var3 = var1->acttype;
                if (((GameData_getSprite(self->ChrGameData[var3]) != NULL) && (SpriteData_getData__0(GameData_getSprite(self->ChrGameData[var3])) != NULL))) {   /* sem dados (textura/bin que falhou): nao desenha */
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
                    (var1->iSpriteStatus[16] = ((int16_t)(((var4[(var1->iSpriteStatus[19] + 10)] & 255) | ((var4[((var1->iSpriteStatus[19] + 10) + 1)] & 255) << 8)))));
                    int32_t * volatile var5 = var1->iSpriteStatus;
                    (var5[19] += 16);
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
                    j2c_virt_SpriteRun_1((void *)(self), var1);
                    }
                }
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                if (Utility_DebugMode2()) {
                    Utility_showToast__0(TCBManajer_ExceptionReturn(e), true);
                }
                return;
            }
        }
    }
}
