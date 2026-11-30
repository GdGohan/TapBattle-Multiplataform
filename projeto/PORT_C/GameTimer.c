/* j2c v4: GameTimer */
#include "j2c_all.h"

void GameTimer___init__0(GameTimer *self) {
    if (!self) return;
    GameTimer_Init(self, 10);
}

GameTimer *GameTimer_new__0(void) {
    GameTimer *self = (GameTimer *)J2C_OBJECT_CALLOC(1, sizeof(GameTimer));
    if (!self) return NULL;
    self->__cls = GameTimer_CLSID;
    self->startTime = 0;
    self->suspendTime = 0;
    self->time = 10;
    GameTimer___init__0(self);
    return self;
}

void GameTimer___init__1(GameTimer *self, int32_t i) {
    if (!self) return;
    GameTimer_Init(self, i);
}

GameTimer *GameTimer_new__1(int32_t i) {
    GameTimer *self = (GameTimer *)J2C_OBJECT_CALLOC(1, sizeof(GameTimer));
    if (!self) return NULL;
    self->__cls = GameTimer_CLSID;
    self->startTime = 0;
    self->suspendTime = 0;
    self->time = 10;
    GameTimer___init__1(self, i);
    return self;
}

/* completo: 0 TODO */
void GameTimer_Init(GameTimer *self, int32_t i) {
    (self->time = i);
}

/* completo: 0 TODO */
int32_t GameTimer_GetTimerCnt(GameTimer *self) {
    return (((int32_t)(((intptr_t)(J2C_millis()) - (intptr_t)(self->startTime)))) / self->time);
}

/* completo: 0 TODO */
void GameTimer_Release(GameTimer *self) {
}

/* completo: 0 TODO */
void GameTimer_Resume(GameTimer *self) {
    int64_t currentTimeMillis = ((intptr_t)(J2C_millis()) - (intptr_t)(self->suspendTime));
    if ((currentTimeMillis > 0)) {
        {
        (self->startTime += currentTimeMillis);
        }
    }
}

/* completo: 0 TODO */
void GameTimer_SetTimer(GameTimer *self, int32_t i) {
    GameTimer_Init(self, i);
}

/* completo: 0 TODO */
void GameTimer_Start(GameTimer *self) {
    (self->startTime = J2C_millis());
    (self->suspendTime = 0);
}

/* completo: 0 TODO */
void GameTimer_Stop(GameTimer *self) {
}

/* completo: 0 TODO */
void GameTimer_Suspend(GameTimer *self) {
    (self->suspendTime = J2C_millis());
}

