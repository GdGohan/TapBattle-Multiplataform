/* j2c v4: AutoCardTask */
#include "j2c_all.h"

void AutoCardTask___init(AutoCardTask *self, TCBManajer * var1) {
    if (!self) return;
    (self->this$0 = var1);
    (self->bEnd = false);
    (self->bCancel = false);
    (self->iError = 0);
    (self->_charNo = 0);
    (self->_cost_max = 0);
    (self->_type = 0);
    (self->_iCardBufVal = 0);
    (self->_iCardWork = J2C_NEWARR2(int32_t *, 2, 8));
    (self->_iCardBufCount = 0);
    (self->_iCardBuf = NULL);
    (self->_bCardLevelBuf = NULL);
    (self->_iCardVal = NULL);
    (self->_iCardCost = NULL);
}

AutoCardTask *AutoCardTask_new(TCBManajer *j2c_outer, TCBManajer * var1) {
    AutoCardTask *self = (AutoCardTask *)J2C_OBJECT_CALLOC(1, sizeof(AutoCardTask));
    if (!self) return NULL;
    self->__cls = AutoCardTask_CLSID;
    self->j2c_outer = j2c_outer;
    AutoCardTask___init(self, var1);
    return self;
}

/* completo: 0 TODO */
void AutoCardTask_CardFlash(AutoCardTask *self, int32_t var1) {
    if ((self->_iCardBufVal < var1)) {
        {
        (self->_iCardBufVal = var1);
        for ((var1 = 0); (var1 < 8); (++var1)) {
            {
            (self->_iCardWork[0][var1] = self->_iCardWork[1][var1]);
            }
        }
        }
    }
}

/* completo: 0 TODO */
void AutoCardTask_atCardBuf(AutoCardTask *self, int32_t var1, int32_t var2) {
    (self->_iCardBufCount = 0);
    for (int32_t var3 = 1; (var3 < 90); (++var3)) {
        {
        int32_t var4 = j2c_virt_GetCardLevel_2((void *)(self->this$0), TCBManajer_access$000(self->this$0), var3);
        if (((var4 >= 0) && (((int16_t)((((self->this$0->pGameData->piGameData[(((self->this$0->pGameData->piGameDataPos[(var3 + 170)] + (self->this$0->pGameData->piGameDataXSize[(var3 + 170)] * 48)) + (var4 * 2)) + 1)] & 255) << 8) | (self->this$0->pGameData->piGameData[((self->this$0->pGameData->piGameDataPos[(var3 + 170)] + (self->this$0->pGameData->piGameDataXSize[(var3 + 170)] * 48)) + (var4 * 2))] & 255)))) <= var1))) {
            {
            (self->_iCardBuf[self->_iCardBufCount] = var3);
            (self->_bCardLevelBuf[self->_iCardBufCount] = ((int8_t)(var4)));
            (self->_iCardCost[self->_iCardBufCount] = ((int16_t)((((self->this$0->pGameData->piGameData[(((self->this$0->pGameData->piGameDataPos[(var3 + 170)] + (self->this$0->pGameData->piGameDataXSize[(var3 + 170)] * 48)) + (var4 * 2)) + 1)] & 255) << 8) | (self->this$0->pGameData->piGameData[((self->this$0->pGameData->piGameDataPos[(var3 + 170)] + (self->this$0->pGameData->piGameDataXSize[(var3 + 170)] * 48)) + (var4 * 2))] & 255)))));
            int32_t var5;
            int32_t * var6;
            switch (var2) {
            case 0:
                (self->_iCardVal[self->_iCardBufCount] = ((int16_t)((((self->this$0->pGameData->piGameData[(((self->this$0->pGameData->piGameDataPos[(var3 + 170)] + (self->this$0->pGameData->piGameDataXSize[(var3 + 170)] * 50)) + (var4 * 2)) + 1)] & 255) << 8) | (self->this$0->pGameData->piGameData[((self->this$0->pGameData->piGameDataPos[(var3 + 170)] + (self->this$0->pGameData->piGameDataXSize[(var3 + 170)] * 50)) + (var4 * 2))] & 255)))));
                (var6 = self->_iCardVal);
                (var5 = self->_iCardBufCount);
                (var6[var5] += ((int16_t)((((self->this$0->pGameData->piGameData[(((self->this$0->pGameData->piGameDataPos[(var3 + 170)] + (self->this$0->pGameData->piGameDataXSize[(var3 + 170)] * 52)) + (var4 * 2)) + 1)] & 255) << 8) | (self->this$0->pGameData->piGameData[((self->this$0->pGameData->piGameDataPos[(var3 + 170)] + (self->this$0->pGameData->piGameDataXSize[(var3 + 170)] * 52)) + (var4 * 2))] & 255)))));
                (var6 = self->_iCardVal);
                (var5 = self->_iCardBufCount);
                (var6[var5] += (((int16_t)((((self->this$0->pGameData->piGameData[(((self->this$0->pGameData->piGameDataPos[(var3 + 170)] + (self->this$0->pGameData->piGameDataXSize[(var3 + 170)] * 6)) + (var4 * 2)) + 1)] & 255) << 8) | (self->this$0->pGameData->piGameData[((self->this$0->pGameData->piGameDataPos[(var3 + 170)] + (self->this$0->pGameData->piGameDataXSize[(var3 + 170)] * 6)) + (var4 * 2))] & 255)))) * 1000));
                (var6 = self->_iCardVal);
                (var5 = self->_iCardBufCount);
                (var6[var5] += (((int16_t)((((self->this$0->pGameData->piGameData[(((self->this$0->pGameData->piGameDataPos[(var3 + 170)] + (self->this$0->pGameData->piGameDataXSize[(var3 + 170)] * 12)) + (var4 * 2)) + 1)] & 255) << 8) | (self->this$0->pGameData->piGameData[((self->this$0->pGameData->piGameDataPos[(var3 + 170)] + (self->this$0->pGameData->piGameDataXSize[(var3 + 170)] * 12)) + (var4 * 2))] & 255)))) * 1000));
                break;
            case 1:
                (self->_iCardVal[self->_iCardBufCount] = ((int16_t)((((self->this$0->pGameData->piGameData[(((self->this$0->pGameData->piGameDataPos[(var3 + 170)] + (self->this$0->pGameData->piGameDataXSize[(var3 + 170)] * 50)) + (var4 * 2)) + 1)] & 255) << 8) | (self->this$0->pGameData->piGameData[((self->this$0->pGameData->piGameDataPos[(var3 + 170)] + (self->this$0->pGameData->piGameDataXSize[(var3 + 170)] * 50)) + (var4 * 2))] & 255)))));
                (var6 = self->_iCardVal);
                (var5 = self->_iCardBufCount);
                (var6[var5] += (((int16_t)((((self->this$0->pGameData->piGameData[(((self->this$0->pGameData->piGameDataPos[(var3 + 170)] + (self->this$0->pGameData->piGameDataXSize[(var3 + 170)] * 6)) + (var4 * 2)) + 1)] & 255) << 8) | (self->this$0->pGameData->piGameData[((self->this$0->pGameData->piGameDataPos[(var3 + 170)] + (self->this$0->pGameData->piGameDataXSize[(var3 + 170)] * 6)) + (var4 * 2))] & 255)))) * 1000));
                break;
            default:
                (self->_iCardVal[self->_iCardBufCount] = ((int16_t)((((self->this$0->pGameData->piGameData[(((self->this$0->pGameData->piGameDataPos[(var3 + 170)] + (self->this$0->pGameData->piGameDataXSize[(var3 + 170)] * 52)) + (var4 * 2)) + 1)] & 255) << 8) | (self->this$0->pGameData->piGameData[((self->this$0->pGameData->piGameDataPos[(var3 + 170)] + (self->this$0->pGameData->piGameDataXSize[(var3 + 170)] * 52)) + (var4 * 2))] & 255)))));
                (var6 = self->_iCardVal);
                (var5 = self->_iCardBufCount);
                (var6[var5] += (((int16_t)((((self->this$0->pGameData->piGameData[(((self->this$0->pGameData->piGameDataPos[(var3 + 170)] + (self->this$0->pGameData->piGameDataXSize[(var3 + 170)] * 12)) + (var4 * 2)) + 1)] & 255) << 8) | (self->this$0->pGameData->piGameData[((self->this$0->pGameData->piGameDataPos[(var3 + 170)] + (self->this$0->pGameData->piGameDataXSize[(var3 + 170)] * 12)) + (var4 * 2))] & 255)))) * 1000));
            }
            (++self->_iCardBufCount);
            }
        }
        }
    }
}

/* completo: 0 TODO */
void AutoCardTask_atCardSet(AutoCardTask *self, int32_t var1, int32_t var2, int32_t var3, int32_t var4, int32_t var5, int32_t var6) {
    if ((!self->bCancel)) {
        {
        if ((var1 >= 8)) {
            {
            AutoCardTask_CardFlash(self, var5);
            }
        } else {
            {
            int32_t var8 = var2;
            for (int32_t var7 = var2; (var7 < self->_iCardBufCount); (var8 = var2)) {
                {
                (self->_iCardWork[1][var1] = self->_iCardBuf[var7]);
                int32_t var9 = self->_iCardCost[var7];
                int32_t var10 = self->_iCardVal[var7];
                if (((var4 + var9) <= var3)) {
                    {
                    (var2 = (var8 + 1));
                    AutoCardTask_atCardSet(self, (var1 + 1), var2, var3, (var4 + var9), (var5 + var10), var6);
                    }
                } else {
                    {
                    (var2 = var8);
                    if (((var4 + var9) > var3)) {
                        {
                        (self->_iCardWork[1][var1] = 0);
                        AutoCardTask_CardFlash(self, var5);
                        (var2 = (var8 + 1));
                        }
                    }
                    }
                }
                (++var7);
                }
            }
            (self->_iCardWork[1][var1] = 0);
            AutoCardTask_CardFlash(self, var5);
            }
        }
        }
    }
}

/* completo: 0 TODO */
void AutoCardTask_cancel(AutoCardTask *self) {
    (self->bCancel = true);
}

/* completo: 0 TODO */
int32_t AutoCardTask_get(AutoCardTask *self, int32_t var1) {
    return self->_iCardWork[0][var1];
}

/* completo: 0 TODO */
int32_t AutoCardTask_getError(AutoCardTask *self) {
    return self->iError;
}

/* completo: 0 TODO */
bool AutoCardTask_isEnd(AutoCardTask *self) {
    return self->bEnd;
}

/* completo: 0 TODO */
void AutoCardTask_run(AutoCardTask *self) {
    {
    {
    bool var10001;
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (self->_iCardBuf = J2C_NEWARR(int32_t, 90));
    (self->_bCardLevelBuf = J2C_NEWARR(int8_t, 90));
    (self->_iCardVal = J2C_NEWARR(int32_t, 90));
    (self->_iCardCost = J2C_NEWARR(int32_t, 90));
    AutoCardTask_atCardBuf(self, self->_cost_max, self->_type);
    int32_t var1 = 0;
    while (true) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        if ((var1 >= self->_iCardBufCount)) {
            {
            goto J2C_BRK_1;
            }
        }
        if (self->bCancel) {
            {
            break;
            }
        }
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        AutoCardTask_atCardSet(self, 0, var1, self->_cost_max, 0, 0, self->_type);
        (++var1);
        }
    }
    (var1 = 0);
    while (true) {
        {
        if ((var1 >= 8)) {
            {
            goto J2C_BRK_1;
            }
        }
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (self->_iCardWork[0][var1] = 0);
        (self->_iCardWork[1][var1] = 0);
        (++var1);
        }
    }
    }
    J2C_BRK_2:;
    (self->iError = 1);
    }
    J2C_BRK_1:;
    (self->_iCardBuf = NULL);
    (self->_bCardLevelBuf = NULL);
    (self->_iCardVal = NULL);
    (self->_iCardCost = NULL);
    (self->bEnd = true);
}

/* completo: 0 TODO */
void AutoCardTask_start(AutoCardTask *self, int32_t var1, int32_t var2, int32_t var3) {
    (self->_iCardBufVal = 0);
    (self->iError = 0);
    for (int32_t var4 = 0; (var4 < 8); (++var4)) {
        {
        (self->_iCardWork[0][var4] = 0);
        (self->_iCardWork[1][var4] = 0);
        }
    }
    (self->_charNo = var1);
    (self->_cost_max = var2);
    (self->_type = var3);
    (self->bEnd = false);
    (self->bCancel = false);
    Thread_start(Thread_new((Task)j2c_tramp_Task_run_0, (void *)(self)));
}

