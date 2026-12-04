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
void AutoCardTask_atCardBuf(AutoCardTask *self, int32_t var1, int32_t var2) {
    (self->_iCardBufCount = 0);
    for (int32_t var3 = 1; (var3 < 90); (++var3)) {
        {
        int32_t var4 = j2c_virt_GetCardLevel_2((void *)(self->this$0), TCBManajer_access$000(self->this$0), var3);
        if ((((var4 >= 0) && (var4 < self->this$0->pGameData->piGameDataXSize[(var3 + 170)])) && (((int16_t)((((self->this$0->pGameData->piGameData[(((self->this$0->pGameData->piGameDataPos[(var3 + 170)] + (self->this$0->pGameData->piGameDataXSize[(var3 + 170)] * 48)) + (var4 * 2)) + 1)] & 255) << 8) | (self->this$0->pGameData->piGameData[((self->this$0->pGameData->piGameDataPos[(var3 + 170)] + (self->this$0->pGameData->piGameDataXSize[(var3 + 170)] * 48)) + (var4 * 2))] & 255)))) <= var1))) {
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
void AutoCardTask_pickBest(AutoCardTask *self) {
    int32_t w = (self->_cost_max + 1);
    if ((w <= 0)) {
        return;
    }
    int32_t * best = J2C_NEWARR(int32_t, (9 * w));
    int8_t * pick = J2C_NEWARR(int8_t, ((9 * w) * 8));
    for (int32_t i = 1; (i < (9 * w)); (++i)) {
        (best[i] = (-1));
    }
    for (int32_t i = 0; ((i < self->_iCardBufCount) && (!self->bCancel)); (++i)) {
        {
        int32_t cost = self->_iCardCost[i];
        if ((cost < 0)) {
            continue;
        }
        for (int32_t n = 7; (n >= 0); (--n)) {
            {
            for (int32_t c = (self->_cost_max - cost); (c >= 0); (--c)) {
                {
                int32_t from = ((n * w) + c);
                int32_t to = ((from + w) + cost);
                if (((best[from] < 0) || ((best[from] + self->_iCardVal[i]) <= best[to]))) {
                    continue;
                }
                (best[to] = (best[from] + self->_iCardVal[i]));
                for (int32_t k = 0; (k < n); (++k)) {
                    (pick[((to * 8) + k)] = pick[((from * 8) + k)]);
                }
                (pick[((to * 8) + n)] = ((int8_t)(self->_iCardBuf[i])));
                }
            }
            }
        }
        }
    }
    for (int32_t i = w; (i < (9 * w)); (++i)) {
        {
        if ((best[i] <= self->_iCardBufVal)) {
            continue;
        }
        (self->_iCardBufVal = best[i]);
        for (int32_t k = 0; (k < 8); (++k)) {
            (self->_iCardWork[0][k] = ((k < (i / w)) ? pick[((i * 8) + k)] : 0));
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
    (self->_iCardBuf = J2C_NEWARR(int32_t, 90));
    (self->_bCardLevelBuf = J2C_NEWARR(int8_t, 90));
    (self->_iCardVal = J2C_NEWARR(int32_t, 90));
    (self->_iCardCost = J2C_NEWARR(int32_t, 90));
    AutoCardTask_atCardBuf(self, self->_cost_max, self->_type);
    AutoCardTask_pickBest(self);
    if (self->bCancel) {
        (self->iError = 1);
    }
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

