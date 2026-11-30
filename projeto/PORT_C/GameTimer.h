/* j2c v4: GameTimer (de GameTimer.java) */
#ifndef J2C_GAMETIMER_H
#define J2C_GAMETIMER_H

typedef struct GameTimer {
    int32_t __cls;
    int64_t startTime;
    int64_t suspendTime;
    int32_t time;
} GameTimer;


void GameTimer___init__0(GameTimer *self);
GameTimer *GameTimer_new__0(void);
void GameTimer___init__1(GameTimer *self, int32_t i);
GameTimer *GameTimer_new__1(int32_t i);
void GameTimer_Init(GameTimer *self, int32_t i);
int32_t GameTimer_GetTimerCnt(GameTimer *self);
void GameTimer_Release(GameTimer *self);
void GameTimer_Resume(GameTimer *self);
void GameTimer_SetTimer(GameTimer *self, int32_t i);
void GameTimer_Start(GameTimer *self);
void GameTimer_Stop(GameTimer *self);
void GameTimer_Suspend(GameTimer *self);
#endif
