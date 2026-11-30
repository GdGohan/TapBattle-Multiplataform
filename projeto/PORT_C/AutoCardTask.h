/* j2c v4: AutoCardTask (de TCBManajer.java) */
#ifndef J2C_AUTOCARDTASK_H
#define J2C_AUTOCARDTASK_H

typedef struct AutoCardTask {
    int32_t __cls;
    TCBManajer *j2c_outer;
    int8_t * _bCardLevelBuf;
    int32_t _charNo;
    int32_t _cost_max;
    int32_t * _iCardBuf;
    int32_t _iCardBufCount;
    int32_t _iCardBufVal;
    int32_t * _iCardCost;
    int32_t * _iCardVal;
    int32_t * * _iCardWork;
    int32_t _type;
    bool bCancel;
    bool bEnd;
    int32_t iError;
    TCBManajer * this$0;
} AutoCardTask;


void AutoCardTask___init(AutoCardTask *self, TCBManajer * var1);
AutoCardTask *AutoCardTask_new(TCBManajer *j2c_outer, TCBManajer * var1);
void AutoCardTask_CardFlash(AutoCardTask *self, int32_t var1);
void AutoCardTask_atCardBuf(AutoCardTask *self, int32_t var1, int32_t var2);
void AutoCardTask_atCardSet(AutoCardTask *self, int32_t var1, int32_t var2, int32_t var3, int32_t var4, int32_t var5, int32_t var6);
void AutoCardTask_cancel(AutoCardTask *self);
int32_t AutoCardTask_get(AutoCardTask *self, int32_t var1);
int32_t AutoCardTask_getError(AutoCardTask *self);
bool AutoCardTask_isEnd(AutoCardTask *self);
void AutoCardTask_run(AutoCardTask *self);
void AutoCardTask_start(AutoCardTask *self, int32_t var1, int32_t var2, int32_t var3);
#endif
