/* j2c v4: KeyData */
#include "j2c_all.h"

int32_t KeyData_BUF_MAX;
void KeyData___init(KeyData *self) {
    if (!self) return;
    KeyData_Init(self);
}

KeyData *KeyData_new(void) {
    KeyData *self = (KeyData *)J2C_OBJECT_CALLOC(1, sizeof(KeyData));
    if (!self) return NULL;
    self->__cls = KeyData_CLSID;
    self->BaseX = J2C_NEWARR(int32_t, 10);
    self->BaseY = J2C_NEWARR(int32_t, 10);
    self->BeginTouch = J2C_NEWARR(int32_t, 10);
    self->ID = J2C_NEWARR(int32_t, 10);
    self->MoveX = J2C_NEWARR(int32_t, 10);
    self->MoveY = J2C_NEWARR(int32_t, 10);
    self->OldX = J2C_NEWARR(int32_t, 10);
    self->OldY = J2C_NEWARR(int32_t, 10);
    self->Space = J2C_NEWARR(int32_t, 10);
    self->SpeedX = J2C_NEWARR(int32_t, 10);
    self->SpeedY = J2C_NEWARR(int32_t, 10);
    self->X = J2C_NEWARR(int32_t, 10);
    self->Y = J2C_NEWARR(int32_t, 10);
    self->tapCount = J2C_NEWARR(int32_t, KeyData_BUF_MAX);
    self->firstTapTime = J2C_NEWARR(int64_t, KeyData_BUF_MAX);
    self->lastDownTime = J2C_NEWARR(int64_t, KeyData_BUF_MAX);
    self->lastDownX = J2C_NEWARR(int32_t, KeyData_BUF_MAX);
    self->lastDownY = J2C_NEWARR(int32_t, KeyData_BUF_MAX);
    KeyData___init(self);
    return self;
}

/* completo: 0 TODO */
void KeyData_Clear(KeyData *self, int32_t i) {
    int32_t GetIndex = KeyData_GetIndex(self, i);
    if ((GetIndex >= 0)) {
        {
        (self->BaseX[GetIndex] = 0);
        (self->BaseY[GetIndex] = 0);
        (self->X[GetIndex] = 0);
        (self->Y[GetIndex] = 0);
        (self->Space[GetIndex] = 0);
        (self->BeginTouch[GetIndex] = 0);
        (self->ID[GetIndex] = (-1));
        }
    }
}

/* completo: 0 TODO */
void KeyData_ClearBegin(KeyData *self) {
    for (int32_t i = 0; (i < 10); (i++)) {
        {
        (self->BeginTouch[i] = 0);
        }
    }
}

/* completo: 0 TODO */
int32_t KeyData_GetIndex(KeyData *self, int32_t i) {
    for (int32_t i2 = 0; (i2 < 10); (i2++)) {
        {
        if ((i == self->ID[i2])) {
            {
            return i2;
            }
        }
        }
    }
    return (-1);
}

/* completo: 0 TODO */
int32_t KeyData_GetSpace(KeyData *self) {
    for (int32_t i = 0; (i < 10); (i++)) {
        {
        if ((self->ID[i] == (-1))) {
            {
            return i;
            }
        }
        }
    }
    return (-1);
}

/* completo: 0 TODO */
void KeyData_Init(KeyData *self) {
    for (int32_t i = 0; (i < 10); (i++)) {
        {
        (self->X[i] = 0);
        (self->Y[i] = 0);
        (self->Space[i] = 0);
        (self->BeginTouch[i] = 0);
        (self->ID[i] = (-1));
        }
    }
}

/* completo: 0 TODO */
void KeyData_Set(KeyData *self, int32_t i, int32_t i2, int32_t i3, int32_t i4) {
    int32_t GetIndex = KeyData_GetIndex(self, i4);
    if (Utility_ShowTouchPos()) {
        Utility_showToast__1(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("X: ", Str_valueOfI((int32_t)(i))), " Y: "), Str_valueOfI((int32_t)(i2))), " BeginT: "), Str_valueOfI((int32_t)(i3))), " GetIndex: "), Str_valueOfI((int32_t)(GetIndex))), " ID: "), Str_valueOfI((int32_t)(i4))));
    }
    if (((GetIndex >= 0) || ((GetIndex = KeyData_GetSpace(self)) >= 0))) {
        {
        if ((i3 != 0)) {
            {
            (self->BaseX[GetIndex] = i);
            (self->BaseY[GetIndex] = i2);
            (self->OldX[GetIndex] = self->BaseX[GetIndex]);
            (self->OldY[GetIndex] = self->BaseY[GetIndex]);
            }
        } else {
            {
            (self->OldX[GetIndex] = self->X[GetIndex]);
            (self->OldY[GetIndex] = self->Y[GetIndex]);
            }
        }
        (self->X[GetIndex] = i);
        (self->Y[GetIndex] = i2);
        (self->SpeedX[GetIndex] = (self->X[GetIndex] - self->OldX[GetIndex]));
        (self->SpeedY[GetIndex] = (self->Y[GetIndex] - self->OldY[GetIndex]));
        (self->MoveX[GetIndex] = (self->X[GetIndex] - self->BaseX[GetIndex]));
        (self->MoveY[GetIndex] = (self->Y[GetIndex] - self->BaseY[GetIndex]));
        (self->Space[GetIndex] = 1);
        (self->ID[GetIndex] = i4);
        (self->BeginTouch[GetIndex] = i3);
        if ((i3 != 0)) {
            if ((Utility_DebugMode2() && KeyData_checkTap(self, i4, i, i2, 2))) {
                (AndroidGLRender_bDebugPause = (!AndroidGLRender_bDebugPause));
            }
        }
        }
    }
}

/* completo: 0 TODO */
int32_t KeyData_getMoveX(KeyData *self, int32_t i) {
    int32_t GetIndex = KeyData_GetIndex(self, i);
    if ((GetIndex < 0)) {
        {
        return 0;
        }
    }
    return self->MoveX[GetIndex];
}

/* completo: 0 TODO */
int32_t KeyData_getMoveY(KeyData *self, int32_t i) {
    int32_t GetIndex = KeyData_GetIndex(self, i);
    if ((GetIndex < 0)) {
        {
        return 0;
        }
    }
    return self->MoveY[GetIndex];
}

/* completo: 0 TODO */
int32_t KeyData_getSpeedX(KeyData *self, int32_t i) {
    int32_t GetIndex = KeyData_GetIndex(self, i);
    if ((GetIndex < 0)) {
        {
        return 0;
        }
    }
    return self->SpeedX[GetIndex];
}

/* completo: 0 TODO */
int32_t KeyData_getSpeedY(KeyData *self, int32_t i) {
    int32_t GetIndex = KeyData_GetIndex(self, i);
    if ((GetIndex < 0)) {
        {
        return 0;
        }
    }
    return self->SpeedY[GetIndex];
}

/* completo: 0 TODO */
int32_t KeyData_getX(KeyData *self, int32_t i) {
    int32_t GetIndex = KeyData_GetIndex(self, i);
    if ((GetIndex < 0)) {
        {
        return 0;
        }
    }
    return self->X[GetIndex];
}

/* completo: 0 TODO */
int32_t KeyData_getY(KeyData *self, int32_t i) {
    int32_t GetIndex = KeyData_GetIndex(self, i);
    if ((GetIndex < 0)) {
        {
        return 0;
        }
    }
    return self->Y[GetIndex];
}

/* completo: 0 TODO */
bool KeyData_isBeginTouch(KeyData *self, int32_t i) {
    int32_t GetIndex = KeyData_GetIndex(self, i);
    return ((GetIndex >= 0) && (self->BeginTouch[GetIndex] != 0));
}

/* completo: 0 TODO */
bool KeyData_checkDoubleTap(KeyData *self, int32_t id, int32_t x, int32_t y) {
    int32_t idx = KeyData_GetIndex(self, id);
    if ((idx < 0)) {
        return false;
    }
    int64_t now = J2C_millis();
    int64_t delta = (now - self->lastDownTime[idx]);
    if (((delta > 0) && (delta < 250))) {
        {
        int32_t dx = J2C_absI((x - self->lastDownX[idx]));
        int32_t dy = J2C_absI((y - self->lastDownY[idx]));
        if (((dx < 40) && (dy < 40))) {
            {
            (self->lastDownTime[idx] = 0);
            return true;
            }
        }
        }
    }
    (self->lastDownTime[idx] = now);
    (self->lastDownX[idx] = x);
    (self->lastDownY[idx] = y);
    return false;
}

/* completo: 0 TODO */
bool KeyData_checkTap(KeyData *self, int32_t id, int32_t x, int32_t y, int32_t i) {
    if (((x > 25) || (y > 100))) {
        return false;
    }
    int32_t idx = KeyData_GetIndex(self, id);
    if ((idx < 0)) {
        return false;
    }
    int64_t now = J2C_millis();
    if ((self->tapCount[idx] == 0)) {
        {
        (self->tapCount[idx] = 1);
        (self->firstTapTime[idx] = now);
        (self->lastDownX[idx] = x);
        (self->lastDownY[idx] = y);
        return false;
        }
    }
    if (((now - self->firstTapTime[idx]) > 500)) {
        {
        (self->tapCount[idx] = 1);
        (self->firstTapTime[idx] = now);
        (self->lastDownX[idx] = x);
        (self->lastDownY[idx] = y);
        return false;
        }
    }
    if (((J2C_absI((x - self->lastDownX[idx])) > 40) || (J2C_absI((y - self->lastDownY[idx])) > 40))) {
        {
        (self->tapCount[idx] = 1);
        (self->firstTapTime[idx] = now);
        (self->lastDownX[idx] = x);
        (self->lastDownY[idx] = y);
        return false;
        }
    }
    (self->tapCount[idx]++);
    if ((self->tapCount[idx] == i)) {
        {
        (self->tapCount[idx] = 0);
        (self->firstTapTime[idx] = 0);
        return true;
        }
    }
    return false;
}

void KeyData__clinit(void) {
    KeyData_BUF_MAX = 10;
}

