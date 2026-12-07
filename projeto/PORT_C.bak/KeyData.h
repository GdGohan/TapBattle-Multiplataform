/* j2c v4: KeyData (de KeyData.java) */
#ifndef J2C_KEYDATA_H
#define J2C_KEYDATA_H

typedef struct KeyData {
    int32_t __cls;
    int32_t * BaseX;
    int32_t * BaseY;
    int32_t * BeginTouch;
    int32_t * ID;
    int32_t * MoveX;
    int32_t * MoveY;
    int32_t * OldX;
    int32_t * OldY;
    int32_t * Space;
    int32_t * SpeedX;
    int32_t * SpeedY;
    int32_t * X;
    int32_t * Y;
    int32_t * tapCount;
    int64_t * firstTapTime;
    int64_t * lastDownTime;
    int32_t * lastDownX;
    int32_t * lastDownY;
} KeyData;

extern int32_t KeyData_BUF_MAX;

void KeyData___init(KeyData *self);
KeyData *KeyData_new(void);
void KeyData_Clear(KeyData *self, int32_t i);
void KeyData_ClearBegin(KeyData *self);
int32_t KeyData_GetIndex(KeyData *self, int32_t i);
int32_t KeyData_GetSpace(KeyData *self);
void KeyData_Init(KeyData *self);
void KeyData_Set(KeyData *self, int32_t i, int32_t i2, int32_t i3, int32_t i4);
int32_t KeyData_getMoveX(KeyData *self, int32_t i);
int32_t KeyData_getMoveY(KeyData *self, int32_t i);
int32_t KeyData_getSpeedX(KeyData *self, int32_t i);
int32_t KeyData_getSpeedY(KeyData *self, int32_t i);
int32_t KeyData_getX(KeyData *self, int32_t i);
int32_t KeyData_getY(KeyData *self, int32_t i);
bool KeyData_isBeginTouch(KeyData *self, int32_t i);
bool KeyData_checkDoubleTap(KeyData *self, int32_t id, int32_t x, int32_t y);
bool KeyData_checkTap(KeyData *self, int32_t id, int32_t x, int32_t y, int32_t i);
void KeyData__clinit(void);
#endif
