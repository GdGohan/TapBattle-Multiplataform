/* j2c v4: Controller (de Controller.java) */
#ifndef J2C_CONTROLLER_H
#define J2C_CONTROLLER_H

typedef struct Controller {
    int32_t __cls;
    int32_t OldID;
    int32_t TapNG;
    int32_t TapPullX;
    int32_t TapPullXBuf;
    int32_t TapPullY;
    int32_t TapPullYBuf;
    int32_t TapSingleX;
    int32_t TapSingleY;
    int64_t TapStartTime;
    int64_t TapTime;
    int32_t TapType;
    int32_t TapX;
    int32_t TapY;
} Controller;

extern GamePad * Controller_gamePad;

void Controller___init(Controller *self);
Controller *Controller_new(void);
int32_t Controller_AddPad(Controller *self, int32_t var1, int32_t var2, int32_t var3, int32_t var4, int32_t var5, int32_t var6);
void Controller_ClearKey(Controller *self);
int32_t Controller_GetCenterX(Controller *self, int32_t var1);
int32_t Controller_GetCenterY(Controller *self, int32_t var1);
int32_t Controller_GetCount(Controller *self);
int32_t Controller_GetKeepFrame(Controller *self, int32_t var1);
int32_t Controller_GetKey(Controller *self, int32_t var1, int32_t var2);
int32_t Controller_GetRange(Controller *self, int32_t var1, int32_t var2);
int32_t Controller_GetSpeed(Controller *self, int32_t var1);
int32_t Controller_GetStatus(Controller *self, int32_t var1, int32_t var2);
int32_t Controller_GetStickAngles(Controller *self, int32_t var1);
float Controller_GetStickRange(Controller *self, int32_t var1);
int32_t Controller_GetTapPullX(Controller *self);
int32_t Controller_GetTapPullY(Controller *self);
int32_t Controller_GetTapType(Controller *self);
int32_t Controller_GetTapX(Controller *self);
int32_t Controller_GetTapY(Controller *self);
int32_t Controller_GetX(Controller *self, int32_t var1);
int32_t Controller_GetY(Controller *self, int32_t var1);
void Controller_Init(Controller *self);
void Controller_KeyLock(Controller *self, int32_t var1, bool var2);
void Controller_SetKey(Controller *self, KeyData * var1);
void Controller_SetKeyCode(Controller *self, int32_t var1, int32_t var2, int32_t var3);
void Controller_SetPad(Controller *self, int32_t var1, int32_t var2, int32_t var3, int32_t var4, int32_t var5);
void Controller_SetPad_Pos(Controller *self, int32_t var1, int32_t var2, int32_t var3);
void Controller_SetSkipKey(Controller *self, int32_t var1, int32_t var2);
void Controller__clinit(void);
#endif
