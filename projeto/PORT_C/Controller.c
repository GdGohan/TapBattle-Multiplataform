/* j2c v4: Controller */
#include "j2c_all.h"

GamePad * Controller_gamePad;
void Controller___init(Controller *self) {
    if (!self) return;
    (Controller_gamePad = GamePad_new(self, self));
}

Controller *Controller_new(void) {
    Controller *self = (Controller *)J2C_OBJECT_CALLOC(1, sizeof(Controller));
    if (!self) return NULL;
    self->__cls = Controller_CLSID;
    self->OldID = 0;
    self->TapNG = 0;
    self->TapPullX = 0;
    self->TapPullXBuf = 0;
    self->TapPullY = 0;
    self->TapPullYBuf = 0;
    self->TapSingleX = 0;
    self->TapSingleY = 0;
    self->TapStartTime = 0LL;
    self->TapTime = 0LL;
    self->TapType = (-1);
    self->TapX = 0;
    self->TapY = 0;
    Controller___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t Controller_AddPad(Controller *self, int32_t var1, int32_t var2, int32_t var3, int32_t var4, int32_t var5, int32_t var6) {
    if (((((var1 != 404) || (var2 != 176)) && (var1 != 240)) && ((var1 != 430) || (var2 != 20)))) {
        {
        (var1 = Utility_GetXAR(var1));
        }
    }
    int32_t var7 = Controller_gamePad->buttonCount;
    (Controller_gamePad->buttonObj[var7]->SkipKey = 0);
    (Controller_gamePad->buttonObj[var7]->iKeepFrame = 0);
    (Controller_gamePad->buttonObj[var7]->Pos[0] = var1);
    (Controller_gamePad->buttonObj[var7]->Pos[1] = var2);
    if ((((((var5 != 7) && (var5 != 5)) && (var5 != 2)) && (var5 != 3)) && (var5 != 6))) {
        {
        (Controller_gamePad->buttonObj[var7]->Range[0] = (var3 >> 1));
        (Controller_gamePad->buttonObj[var7]->Range[1] = (var4 >> 1));
        }
    } else {
        {
        (Controller_gamePad->buttonObj[var7]->Range[0] = var3);
        (Controller_gamePad->buttonObj[var7]->Range[1] = var4);
        int32_t xnow = Utility_GetXAR((-100));
        (Controller_gamePad->buttonObj[var7]->PosNow[0] = xnow);
        (Controller_gamePad->buttonObj[var7]->PosNow[1] = (-100));
        }
    }
    (Controller_gamePad->buttonObj[var7]->Type = var5);
    (Controller_gamePad->buttonObj[var7]->KeyCode[0] = var6);
    (Controller_gamePad->buttonObj[var7]->Pross = 0);
    (Controller_gamePad->buttonObj[var7]->Status = 0);
    (Controller_gamePad->buttonObj[var7]->Key[0] = 0);
    (Controller_gamePad->buttonObj[var7]->Key[1] = 0);
    (Controller_gamePad->buttonObj[var7]->Key[2] = 0);
    GamePad * var8 = Controller_gamePad;
    (++var8->buttonCount);
    return var7;
}

/* completo: 0 TODO */
void Controller_ClearKey(Controller *self) {
    for (int32_t var1 = 0; (var1 < Controller_gamePad->buttonCount); (++var1)) {
        {
        ButtonObject_clear(Controller_gamePad->buttonObj[var1]);
        }
    }
}

/* completo: 0 TODO */
int32_t Controller_GetCenterX(Controller *self, int32_t var1) {
    if ((((Controller_gamePad->buttonObj[var1]->Type != 5) && (Controller_gamePad->buttonObj[var1]->Type != 7)) && (Controller_gamePad->buttonObj[var1]->Type != 6))) {
        {
        if ((Controller_gamePad->buttonObj[var1]->Type == 2)) {
            {
            (var1 = Controller_gamePad->buttonObj[var1]->PosRange[0]);
            }
        } else {
            {
            (var1 = Controller_gamePad->buttonObj[var1]->Pos[0]);
            }
        }
        }
    } else {
        {
        (var1 = Controller_gamePad->buttonObj[var1]->PosNow[0]);
        }
    }
    return var1;
}

/* completo: 0 TODO */
int32_t Controller_GetCenterY(Controller *self, int32_t var1) {
    if ((((Controller_gamePad->buttonObj[var1]->Type != 5) && (Controller_gamePad->buttonObj[var1]->Type != 7)) && (Controller_gamePad->buttonObj[var1]->Type != 6))) {
        {
        if ((Controller_gamePad->buttonObj[var1]->Type == 2)) {
            {
            (var1 = Controller_gamePad->buttonObj[var1]->PosRange[1]);
            }
        } else {
            {
            (var1 = Controller_gamePad->buttonObj[var1]->Pos[1]);
            }
        }
        }
    } else {
        {
        (var1 = Controller_gamePad->buttonObj[var1]->PosNow[1]);
        }
    }
    return var1;
}

/* completo: 0 TODO */
int32_t Controller_GetCount(Controller *self) {
    return Controller_gamePad->buttonCount;
}

/* completo: 0 TODO */
int32_t Controller_GetKeepFrame(Controller *self, int32_t var1) {
    return Controller_gamePad->buttonObj[var1]->iKeepFrame;
}

/* completo: 0 TODO */
int32_t Controller_GetKey(Controller *self, int32_t var1, int32_t var2) {
    if ((var1 < 0)) {
        {
        (var1 = 0);
        }
    } else {
        {
        (var1 = Controller_gamePad->buttonObj[var1]->Key[var2]);
        }
    }
    return var1;
}

/* completo: 0 TODO */
int32_t Controller_GetRange(Controller *self, int32_t var1, int32_t var2) {
    return Controller_gamePad->buttonObj[var1]->Range[var2];
}

/* completo: 0 TODO */
int32_t Controller_GetSpeed(Controller *self, int32_t var1) {
    return J2C_absI(Controller_gamePad->buttonObj[var1]->Speed);
}

/* completo: 0 TODO */
int32_t Controller_GetStatus(Controller *self, int32_t var1, int32_t var2) {
    return (Controller_gamePad->buttonObj[var1]->Status & var2);
}

/* completo: 0 TODO */
int32_t Controller_GetStickAngles(Controller *self, int32_t var1) {
    return Controller_gamePad->buttonObj[var1]->Angle;
}

/* completo: 0 TODO */
float Controller_GetStickRange(Controller *self, int32_t var1) {
    return Controller_gamePad->buttonObj[var1]->StickRange;
}

/* completo: 0 TODO */
int32_t Controller_GetTapPullX(Controller *self) {
    return self->TapPullX;
}

/* completo: 0 TODO */
int32_t Controller_GetTapPullY(Controller *self) {
    return self->TapPullY;
}

/* completo: 0 TODO */
int32_t Controller_GetTapType(Controller *self) {
    return self->TapType;
}

/* completo: 0 TODO */
int32_t Controller_GetTapX(Controller *self) {
    return self->TapX;
}

/* completo: 0 TODO */
int32_t Controller_GetTapY(Controller *self) {
    return self->TapY;
}

/* completo: 0 TODO */
int32_t Controller_GetX(Controller *self, int32_t var1) {
    if ((Controller_gamePad->buttonObj[var1]->Type == 2)) {
        {
        (var1 = Controller_gamePad->buttonObj[var1]->PosNow[0]);
        }
    } else {
        {
        (var1 = Controller_gamePad->buttonObj[var1]->Pos[0]);
        }
    }
    return var1;
}

/* completo: 0 TODO */
int32_t Controller_GetY(Controller *self, int32_t var1) {
    if ((Controller_gamePad->buttonObj[var1]->Type == 2)) {
        {
        (var1 = Controller_gamePad->buttonObj[var1]->PosNow[1]);
        }
    } else {
        {
        (var1 = Controller_gamePad->buttonObj[var1]->Pos[1]);
        }
    }
    return var1;
}

/* completo: 0 TODO */
void Controller_Init(Controller *self) {
    (Controller_gamePad->buttonCount = 0);
}

/* completo: 0 TODO */
void Controller_KeyLock(Controller *self, int32_t var1, bool var2) {
    ButtonObject * var3;
    if (var2) {
        {
        (var3 = Controller_gamePad->buttonObj[var1]);
        (var3->Status |= 2);
        }
    } else {
        {
        (var3 = Controller_gamePad->buttonObj[var1]);
        (var3->Status &= (-3));
        }
    }
}

/* completo: 0 TODO */
void Controller_SetKey(Controller *self, KeyData * var1) {
    (self->TapType = (-1));
    (self->TapX = 0);
    (self->TapY = 0);
    int32_t var6;
    int32_t var7;
    int32_t var8;
    if (((self->TapSingleX != 0) && (self->TapSingleY != 0))) {
        {
        (var7 = KeyData_GetIndex(var1, self->OldID));
        if ((var7 >= 0)) {
            {
            if (((var1->X[var7] != 0) && (var1->Y[var7] != 0))) {
                {
                (var8 = J2C_absI((self->TapSingleX - var1->X[var7])));
                (var6 = J2C_absI((self->TapSingleY - var1->Y[var7])));
                if (((var8 > 20) || (var6 > 20))) {
                    {
                    (self->TapNG = 1);
                    (self->TapPullX = 0);
                    (self->TapPullY = 0);
                    }
                }
                }
            }
            (self->TapPullXBuf = var1->X[var7]);
            (self->TapPullYBuf = var1->Y[var7]);
            }
        }
        if (((var7 < 0) && (self->OldID >= 0))) {
            {
            (self->OldID = (-1));
            if ((self->TapNG == 0)) {
                {
                (self->TapPullX = self->TapPullXBuf);
                (self->TapPullY = self->TapPullYBuf);
                }
            }
            }
        }
        if ((((intptr_t)(J2C_millis()) - (intptr_t)(self->TapStartTime)) > 200LL)) {
            {
            (self->OldID = (-1));
            (self->TapType = (-1));
            if ((self->TapNG == 0)) {
                {
                (self->TapX = self->TapSingleX);
                (self->TapY = self->TapSingleY);
                (self->TapType = 0);
                }
            }
            (self->TapSingleX = 0);
            (self->TapSingleY = 0);
            }
        } else {
            {
            for ((var6 = 0); (var6 < 10); (++var6)) {
                {
                (var7 = var1->ID[var6]);
                if (KeyData_isBeginTouch(var1, var7)) {
                    {
                    (var7 = KeyData_GetIndex(var1, var7));
                    if ((var7 >= 0)) {
                        {
                        (self->OldID = (-1));
                        (var6 = J2C_absI((self->TapSingleX - var1->X[var7])));
                        (var8 = J2C_absI((self->TapSingleY - var1->Y[var7])));
                        if (((var6 < 35) && (var8 < 35))) {
                            {
                            (self->TapX = var1->X[var7]);
                            (self->TapY = var1->Y[var7]);
                            (self->TapType = 1);
                            }
                        } else {
                            {
                            if ((self->TapNG == 0)) {
                                {
                                (self->TapX = self->TapSingleX);
                                (self->TapY = self->TapSingleY);
                                }
                            }
                            (self->TapType = 0);
                            }
                        }
                        (self->TapSingleX = 0);
                        (self->TapSingleY = 0);
                        break;
                        }
                    }
                    }
                }
                }
            }
            }
        }
        }
    } else {
        {
        (self->TapTime = 0LL);
        (self->TapSingleX = 0);
        (self->TapSingleY = 0);
        (self->TapPullX = 0);
        (self->TapPullY = 0);
        for ((var6 = 0); (var6 < 10); (++var6)) {
            {
            (var8 = var1->ID[var6]);
            if (KeyData_isBeginTouch(var1, var8)) {
                {
                (var7 = KeyData_GetIndex(var1, var8));
                if ((var7 >= 0)) {
                    {
                    (self->TapStartTime = J2C_millis());
                    (self->OldID = var8);
                    (self->TapNG = 0);
                    (self->TapSingleX = var1->X[var7]);
                    (self->TapSingleY = var1->Y[var7]);
                    break;
                    }
                }
                }
            }
            }
        }
        }
    }
    for ((var8 = 0); (var8 < Controller_gamePad->buttonCount); (++var8)) {
        {
        int32_t var16 = Controller_gamePad->buttonObj[var8]->Key[2];
        (Controller_gamePad->buttonObj[var8]->Key[0] = 0);
        (Controller_gamePad->buttonObj[var8]->Key[1] = 0);
        (Controller_gamePad->buttonObj[var8]->Key[2] = 0);
        bool var13 = false;
        bool var9 = false;
        bool var10 = false;
        bool var15 = false;
        bool var12 = false;
        bool var11 = false;
        bool var19 = false;
        bool var14 = false;
        if (((Controller_gamePad->buttonObj[var8]->Status & 2) == 0)) {
            {
            double var2;
            double var4;
            ButtonObject * var17;
            bool var18;
            int32_t var20;
            int32_t * var23;
            switch (Controller_gamePad->buttonObj[var8]->Type) {
            case 1:
                (var6 = 0);
                while (true) {
                    {
                    (var19 = var9);
                    if ((var6 >= 10)) {
                        {
                        break;
                        }
                    }
                    if ((var1->ID[var6] >= 0)) {
                        {
                        (var2 = (((double)((var1->X[var6] - 10))) - ((double)(Controller_gamePad->buttonObj[var8]->Pos[0]))));
                        (var4 = (((double)((var1->Y[var6] - 10))) - ((double)(Controller_gamePad->buttonObj[var8]->Pos[1]))));
                        int32_t var21 = J2C_absI(((int32_t)(var2)));
                        (var7 = J2C_absI(((int32_t)(var4))));
                        if ((((Controller_gamePad->buttonObj[var8]->Range[0] > var21) && (Controller_gamePad->buttonObj[var8]->Range[0] > var7)) && ((var21 > 16) || (var7 > 16)))) {
                            {
                            (var7 = (((int32_t)(((atan2(var4, var2) * 180.0) / Math_PI))) + 90));
                            (var6 = var7);
                            if ((var7 < 0)) {
                                {
                                (var6 = (var7 + 360));
                                }
                            }
                            (Controller_gamePad->buttonObj[var8]->Angle = var6);
                            if (((var6 > 20) && (var6 < 160))) {
                                {
                                (var23 = Controller_gamePad->buttonObj[var8]->Key);
                                (var23[2] |= 8);
                                }
                            }
                            if (((var6 > 110) && (var6 < 260))) {
                                {
                                (var23 = Controller_gamePad->buttonObj[var8]->Key);
                                (var23[2] |= 2);
                                }
                            }
                            if (((var6 > 200) && (var6 < 340))) {
                                {
                                (var23 = Controller_gamePad->buttonObj[var8]->Key);
                                (var23[2] |= 4);
                                }
                            }
                            if (((var6 > 300) || (var6 < 60))) {
                                {
                                (var23 = Controller_gamePad->buttonObj[var8]->Key);
                                (var23[2] |= 1);
                                }
                            }
                            (var18 = true);
                            (var17 = Controller_gamePad->buttonObj[var8]);
                            (++var17->iKeepFrame);
                            (Controller_gamePad->buttonObj[var8]->Key[0] = 0);
                            (var19 = var18);
                            if (((Controller_gamePad->buttonObj[var8]->Status & 1) == 0)) {
                                {
                                (var17 = Controller_gamePad->buttonObj[var8]);
                                (var17->Status |= 1);
                                (Controller_gamePad->buttonObj[var8]->Key[0] = Controller_gamePad->buttonObj[var8]->Key[2]);
                                (var19 = var18);
                                }
                            }
                            break;
                            }
                        }
                        }
                    }
                    (++var6);
                    }
                }
                if ((!var19)) {
                    {
                    (Controller_gamePad->buttonObj[var8]->iKeepFrame = 0);
                    if (((Controller_gamePad->buttonObj[var8]->Status & 1) != 0)) {
                        {
                        (var17 = Controller_gamePad->buttonObj[var8]);
                        (var17->Status &= (-2));
                        (Controller_gamePad->buttonObj[var8]->Key[1] = var16);
                        }
                    }
                    }
                }
                break;
            case 2:
                (var7 = 0);
                while (true) {
                    {
                    (var18 = var13);
                    if ((var7 >= 10)) {
                        {
                        break;
                        }
                    }
                    if ((var1->ID[var7] >= 0)) {
                        {
                        (Controller_gamePad->buttonObj[var8]->PosNow[0] = (-100));
                        (Controller_gamePad->buttonObj[var8]->PosNow[1] = (-100));
                        if (((((Controller_gamePad->buttonObj[var8]->Pos[0] < var1->X[var7]) && ((Controller_gamePad->buttonObj[var8]->Pos[0] + Controller_gamePad->buttonObj[var8]->Range[0]) > var1->X[var7])) && (Controller_gamePad->buttonObj[var8]->Pos[1] < var1->Y[var7])) && ((Controller_gamePad->buttonObj[var8]->Pos[1] + Controller_gamePad->buttonObj[var8]->Range[1]) > var1->Y[var7]))) {
                            {
                            (Controller_gamePad->buttonObj[var8]->PosNow[0] = var1->X[var7]);
                            (Controller_gamePad->buttonObj[var8]->PosNow[1] = var1->Y[var7]);
                            if (((Controller_gamePad->buttonObj[var8]->Status & 1) == 0)) {
                                {
                                (var17 = Controller_gamePad->buttonObj[var8]);
                                (var17->Status |= 1);
                                (Controller_gamePad->buttonObj[var8]->PosRange[0] = var1->X[var7]);
                                (Controller_gamePad->buttonObj[var8]->PosRange[1] = var1->Y[var7]);
                                (Controller_gamePad->buttonObj[var8]->Key[2] = 0);
                                (Controller_gamePad->buttonObj[var8]->Key[0] = 0);
                                (Controller_gamePad->buttonObj[var8]->OldKey[2] = 0);
                                }
                            } else {
                                {
                                (var2 = (((double)(var1->X[var7])) - ((double)(Controller_gamePad->buttonObj[var8]->PosRange[0]))));
                                (var4 = (((double)(var1->Y[var7])) - ((double)(Controller_gamePad->buttonObj[var8]->PosRange[1]))));
                                (var7 = J2C_absI(((int32_t)(var2))));
                                (var6 = J2C_absI(((int32_t)(var4))));
                                if (((var7 > 10) || (var6 > 10))) {
                                    {
                                    (var6 = (((int32_t)(((atan2(var4, var2) * 180.0) / Math_PI))) + 90));
                                    (var20 = var6);
                                    if ((var6 < 0)) {
                                        {
                                        (var20 = (var6 + 360));
                                        }
                                    }
                                    (Controller_gamePad->buttonObj[var8]->Angle = var20);
                                    (Controller_gamePad->buttonObj[var8]->Key[0] = 0);
                                    int8_t var22 = 0;
                                    (var6 = var22);
                                    if ((var20 > 20)) {
                                        {
                                        (var6 = var22);
                                        if ((var20 < 160)) {
                                            {
                                            (var6 = (0 | 8));
                                            }
                                        }
                                        }
                                    }
                                    (var7 = var6);
                                    if ((var20 > 110)) {
                                        {
                                        (var7 = var6);
                                        if ((var20 < 260)) {
                                            {
                                            (var7 = (var6 | 2));
                                            }
                                        }
                                        }
                                    }
                                    (var6 = var7);
                                    if ((var20 > 200)) {
                                        {
                                        (var6 = var7);
                                        if ((var20 < 340)) {
                                            {
                                            (var6 = (var7 | 4));
                                            }
                                        }
                                        }
                                    }
                                    {
                                    if ((var20 <= 300)) {
                                        {
                                        (var7 = var6);
                                        if ((var20 >= 60)) {
                                            {
                                            goto J2C_BRK_1;
                                            }
                                        }
                                        }
                                    }
                                    (var7 = (var6 | 1));
                                    }
                                    J2C_BRK_1:;
                                    if ((var7 != Controller_gamePad->buttonObj[var8]->OldKey[2])) {
                                        {
                                        (Controller_gamePad->buttonObj[var8]->Key[0] = var7);
                                        }
                                    }
                                    (Controller_gamePad->buttonObj[var8]->OldKey[2] = var7);
                                    (Controller_gamePad->buttonObj[var8]->Key[2] = var7);
                                    }
                                }
                                }
                            }
                            (var17 = Controller_gamePad->buttonObj[var8]);
                            (++var17->iKeepFrame);
                            (var18 = true);
                            break;
                            }
                        }
                        }
                    }
                    (++var7);
                    }
                }
                if ((!var18)) {
                    {
                    (Controller_gamePad->buttonObj[var8]->iKeepFrame = 0);
                    if (((Controller_gamePad->buttonObj[var8]->Status & 1) != 0)) {
                        {
                        (var17 = Controller_gamePad->buttonObj[var8]);
                        (var17->Status &= (-2));
                        (Controller_gamePad->buttonObj[var8]->Key[1] = var16);
                        (Controller_gamePad->buttonObj[var8]->PosRange[0] = (-65535));
                        (Controller_gamePad->buttonObj[var8]->PosRange[1] = (-65535));
                        (Controller_gamePad->buttonObj[var8]->PosNow[0] = (-100));
                        (Controller_gamePad->buttonObj[var8]->PosNow[1] = (-100));
                        }
                    }
                    }
                }
                break;
            case 3:
                (var7 = 0);
                while (true) {
                    {
                    (var18 = var14);
                    if ((var7 >= 10)) {
                        {
                        break;
                        }
                    }
                    if ((((((var1->ID[var7] >= 0) && (Controller_gamePad->buttonObj[var8]->Pos[0] < var1->X[var7])) && ((Controller_gamePad->buttonObj[var8]->Pos[0] + Controller_gamePad->buttonObj[var8]->Range[0]) > var1->X[var7])) && (Controller_gamePad->buttonObj[var8]->Pos[1] < var1->Y[var7])) && ((Controller_gamePad->buttonObj[var8]->Pos[1] + Controller_gamePad->buttonObj[var8]->Range[1]) > var1->Y[var7]))) {
                        {
                        if (((Controller_gamePad->buttonObj[var8]->Status & 1) == 0)) {
                            {
                            (var17 = Controller_gamePad->buttonObj[var8]);
                            (var17->Status |= 1);
                            (Controller_gamePad->buttonObj[var8]->PosRange[0] = var1->X[var7]);
                            (Controller_gamePad->buttonObj[var8]->PosRange[1] = var1->Y[var7]);
                            (Controller_gamePad->buttonObj[var8]->Counter = 0);
                            (Controller_gamePad->buttonObj[var8]->GestureDirection = (-1));
                            (Controller_gamePad->buttonObj[var8]->Key[2] = 0);
                            (Controller_gamePad->buttonObj[var8]->Key[0] = 0);
                            (Controller_gamePad->buttonObj[var8]->Work[0] = var1->X[var7]);
                            (Controller_gamePad->buttonObj[var8]->Work[1] = var1->Y[var7]);
                            (Controller_gamePad->buttonObj[var8]->Speed = 0);
                            }
                        } else {
                            {
                            if ((Controller_gamePad->buttonObj[var8]->GestureDirection < 0)) {
                                {
                                if ((J2C_absI((var1->X[var7] - Controller_gamePad->buttonObj[var8]->PosRange[0])) > J2C_absI((var1->Y[var7] - Controller_gamePad->buttonObj[var8]->PosRange[1])))) {
                                    {
                                    if (((Controller_gamePad->buttonObj[var8]->PosRange[0] + 5) < var1->X[var7])) {
                                        {
                                        (Controller_gamePad->buttonObj[var8]->GestureDirection = 2);
                                        }
                                    } else if (((Controller_gamePad->buttonObj[var8]->PosRange[0] - 5) > var1->X[var7])) {
                                        {
                                        (Controller_gamePad->buttonObj[var8]->GestureDirection = 3);
                                        }
                                    }
                                    }
                                } else if (((Controller_gamePad->buttonObj[var8]->PosRange[1] + 5) < var1->Y[var7])) {
                                    {
                                    (Controller_gamePad->buttonObj[var8]->GestureDirection = 0);
                                    }
                                } else if (((Controller_gamePad->buttonObj[var8]->PosRange[1] - 5) > var1->Y[var7])) {
                                    {
                                    (Controller_gamePad->buttonObj[var8]->GestureDirection = 1);
                                    }
                                }
                                }
                            }
                            (var17 = Controller_gamePad->buttonObj[var8]);
                            (++var17->Counter);
                            if ((Controller_gamePad->buttonObj[var8]->Counter == 10)) {
                                {
                                (Controller_gamePad->buttonObj[var8]->GestureDirection = 255);
                                }
                            }
                            if (((Controller_gamePad->buttonObj[var8]->GestureDirection >= 0) && (Controller_gamePad->buttonObj[var8]->GestureDirection != 255))) {
                                {
                                switch (Controller_gamePad->buttonObj[var8]->GestureDirection) {
                                case 0:
                                    if (((((Controller_gamePad->buttonObj[var8]->PosRange[0] - 35) < var1->X[var7]) && ((Controller_gamePad->buttonObj[var8]->PosRange[0] + 25) > var1->X[var7])) && ((Controller_gamePad->buttonObj[var8]->PosRange[1] + 50) < var1->Y[var7]))) {
                                        {
                                        (var23 = Controller_gamePad->buttonObj[var8]->Key);
                                        (var23[2] |= ((~Controller_gamePad->buttonObj[var8]->SkipKey) & 1));
                                        (Controller_gamePad->buttonObj[var8]->GestureDirection = 255);
                                        (Controller_gamePad->buttonObj[var8]->Speed = (Controller_gamePad->buttonObj[var8]->PosRange[1] - var1->Y[var7]));
                                        }
                                    }
                                    break;
                                case 1:
                                    if (((((Controller_gamePad->buttonObj[var8]->PosRange[0] - 35) < var1->X[var7]) && ((Controller_gamePad->buttonObj[var8]->PosRange[0] + 25) > var1->X[var7])) && ((Controller_gamePad->buttonObj[var8]->PosRange[1] - 50) > var1->Y[var7]))) {
                                        {
                                        (var23 = Controller_gamePad->buttonObj[var8]->Key);
                                        (var23[2] |= ((~Controller_gamePad->buttonObj[var8]->SkipKey) & 2));
                                        (Controller_gamePad->buttonObj[var8]->GestureDirection = 255);
                                        (Controller_gamePad->buttonObj[var8]->Speed = (Controller_gamePad->buttonObj[var8]->PosRange[1] - var1->Y[var7]));
                                        }
                                    }
                                    break;
                                case 2:
                                    if (((((Controller_gamePad->buttonObj[var8]->PosRange[1] - 25) < var1->Y[var7]) && ((Controller_gamePad->buttonObj[var8]->PosRange[1] + 35) > var1->Y[var7])) && ((Controller_gamePad->buttonObj[var8]->PosRange[0] + 50) < var1->X[var7]))) {
                                        {
                                        (var23 = Controller_gamePad->buttonObj[var8]->Key);
                                        (var23[2] |= ((~Controller_gamePad->buttonObj[var8]->SkipKey) & 4));
                                        (Controller_gamePad->buttonObj[var8]->GestureDirection = 255);
                                        (Controller_gamePad->buttonObj[var8]->Speed = (Controller_gamePad->buttonObj[var8]->PosRange[0] - var1->X[var7]));
                                        }
                                    }
                                    break;
                                case 3:
                                    if (((((Controller_gamePad->buttonObj[var8]->PosRange[1] - 25) < var1->Y[var7]) && ((Controller_gamePad->buttonObj[var8]->PosRange[1] + 35) > var1->Y[var7])) && ((Controller_gamePad->buttonObj[var8]->PosRange[0] - 50) > var1->X[var7]))) {
                                        {
                                        (var23 = Controller_gamePad->buttonObj[var8]->Key);
                                        (var23[2] |= ((~Controller_gamePad->buttonObj[var8]->SkipKey) & 8));
                                        (Controller_gamePad->buttonObj[var8]->GestureDirection = 255);
                                        (Controller_gamePad->buttonObj[var8]->Speed = (Controller_gamePad->buttonObj[var8]->PosRange[0] - var1->X[var7]));
                                        }
                                    }
                                }
                                (Controller_gamePad->buttonObj[var8]->Work[0] = var1->X[var7]);
                                (Controller_gamePad->buttonObj[var8]->Work[1] = var1->Y[var7]);
                                }
                            }
                            }
                        }
                        (var17 = Controller_gamePad->buttonObj[var8]);
                        (++var17->iKeepFrame);
                        (var18 = true);
                        break;
                        }
                    }
                    (++var7);
                    }
                }
                if ((!var18)) {
                    {
                    (Controller_gamePad->buttonObj[var8]->iKeepFrame = 0);
                    if (((Controller_gamePad->buttonObj[var8]->Status & 1) != 0)) {
                        {
                        (var17 = Controller_gamePad->buttonObj[var8]);
                        (var17->Status &= (-2));
                        (Controller_gamePad->buttonObj[var8]->Key[1] = var16);
                        }
                    }
                    }
                }
                break;
            case 4:
                (var6 = 0);
                while (true) {
                    {
                    (var19 = var10);
                    if ((var6 >= 10)) {
                        {
                        break;
                        }
                    }
                    if ((var1->ID[var6] >= 0)) {
                        {
                        (var20 = J2C_absI((Controller_gamePad->buttonObj[var8]->Pos[0] - var1->X[var6])));
                        (var7 = J2C_absI((Controller_gamePad->buttonObj[var8]->Pos[1] - var1->Y[var6])));
                        if (((Controller_gamePad->buttonObj[var8]->Range[0] > var20) && (Controller_gamePad->buttonObj[var8]->Range[0] > var7))) {
                            {
                            (var18 = true);
                            (Controller_gamePad->buttonObj[var8]->Key[2] = Controller_gamePad->buttonObj[var8]->KeyCode[0]);
                            (Controller_gamePad->buttonObj[var8]->Key[0] = 0);
                            (var17 = Controller_gamePad->buttonObj[var8]);
                            (++var17->iKeepFrame);
                            (var19 = var18);
                            if (((Controller_gamePad->buttonObj[var8]->Status & 1) == 0)) {
                                {
                                (var17 = Controller_gamePad->buttonObj[var8]);
                                (var17->Status |= 1);
                                (Controller_gamePad->buttonObj[var8]->Key[0] = Controller_gamePad->buttonObj[var8]->KeyCode[0]);
                                (var19 = var18);
                                }
                            }
                            break;
                            }
                        }
                        }
                    }
                    (++var6);
                    }
                }
                if ((!var19)) {
                    {
                    (Controller_gamePad->buttonObj[var8]->iKeepFrame = 0);
                    if (((Controller_gamePad->buttonObj[var8]->Status & 1) != 0)) {
                        {
                        (var17 = Controller_gamePad->buttonObj[var8]);
                        (var17->Status &= (-2));
                        (Controller_gamePad->buttonObj[var8]->Key[1] = Controller_gamePad->buttonObj[var8]->KeyCode[0]);
                        }
                    }
                    }
                }
                break;
            case 5:
                (var6 = 0);
                while (true) {
                    {
                    (var19 = var15);
                    if ((var6 >= 10)) {
                        {
                        break;
                        }
                    }
                    if ((var1->ID[var6] >= 0)) {
                        {
                        (Controller_gamePad->buttonObj[var8]->PosNow[0] = (-100));
                        (Controller_gamePad->buttonObj[var8]->PosNow[1] = (-100));
                        if (((((Controller_gamePad->buttonObj[var8]->Pos[0] < var1->X[var6]) && ((Controller_gamePad->buttonObj[var8]->Pos[0] + Controller_gamePad->buttonObj[var8]->Range[0]) > var1->X[var6])) && (Controller_gamePad->buttonObj[var8]->Pos[1] < var1->Y[var6])) && ((Controller_gamePad->buttonObj[var8]->Pos[1] + Controller_gamePad->buttonObj[var8]->Range[1]) > var1->Y[var6]))) {
                            {
                            (var19 = true);
                            (Controller_gamePad->buttonObj[var8]->PosNow[0] = (var1->X[var6] - Controller_gamePad->buttonObj[var8]->Pos[0]));
                            (Controller_gamePad->buttonObj[var8]->PosNow[1] = (var1->Y[var6] - Controller_gamePad->buttonObj[var8]->Pos[1]));
                            (Controller_gamePad->buttonObj[var8]->Key[2] = Controller_gamePad->buttonObj[var8]->KeyCode[0]);
                            if (((Controller_gamePad->buttonObj[var8]->Status & 1) == 0)) {
                                {
                                (var17 = Controller_gamePad->buttonObj[var8]);
                                (var17->Status |= 1);
                                (Controller_gamePad->buttonObj[var8]->Key[0] = Controller_gamePad->buttonObj[var8]->KeyCode[0]);
                                }
                            }
                            (var17 = Controller_gamePad->buttonObj[var8]);
                            (++var17->iKeepFrame);
                            break;
                            }
                        }
                        }
                    }
                    (++var6);
                    }
                }
                if ((!var19)) {
                    {
                    (Controller_gamePad->buttonObj[var8]->iKeepFrame = 0);
                    if (((Controller_gamePad->buttonObj[var8]->Status & 1) != 0)) {
                        {
                        (var17 = Controller_gamePad->buttonObj[var8]);
                        (var17->Status &= (-2));
                        (Controller_gamePad->buttonObj[var8]->Key[1] = Controller_gamePad->buttonObj[var8]->KeyCode[0]);
                        }
                    }
                    }
                }
                break;
            case 6:
                (var6 = 0);
                while (true) {
                    {
                    (var19 = var12);
                    if ((var6 >= 10)) {
                        {
                        break;
                        }
                    }
                    if ((var1->ID[var6] >= 0)) {
                        {
                        (Controller_gamePad->buttonObj[var8]->PosNow[0] = (-100));
                        (Controller_gamePad->buttonObj[var8]->PosNow[1] = (-100));
                        if (((((Controller_gamePad->buttonObj[var8]->Pos[0] < var1->X[var6]) && ((Controller_gamePad->buttonObj[var8]->Pos[0] + Controller_gamePad->buttonObj[var8]->Range[0]) > var1->X[var6])) && (Controller_gamePad->buttonObj[var8]->Pos[1] < var1->Y[var6])) && ((Controller_gamePad->buttonObj[var8]->Pos[1] + Controller_gamePad->buttonObj[var8]->Range[1]) > var1->Y[var6]))) {
                            {
                            (Controller_gamePad->buttonObj[var8]->PosNow[0] = (var1->X[var6] - Controller_gamePad->buttonObj[var8]->Pos[0]));
                            (Controller_gamePad->buttonObj[var8]->PosNow[1] = (var1->Y[var6] - Controller_gamePad->buttonObj[var8]->Pos[1]));
                            (var9 = true);
                            (var17 = Controller_gamePad->buttonObj[var8]);
                            (++var17->iKeepFrame);
                            (var19 = var9);
                            if (((Controller_gamePad->buttonObj[var8]->Status & 1) == 0)) {
                                {
                                (Controller_gamePad->buttonObj[var8]->PosRange[0] = (var1->X[var6] - Controller_gamePad->buttonObj[var8]->Pos[0]));
                                (Controller_gamePad->buttonObj[var8]->PosRange[1] = (var1->Y[var6] - Controller_gamePad->buttonObj[var8]->Pos[1]));
                                (var17 = Controller_gamePad->buttonObj[var8]);
                                (var17->Status |= 1);
                                (var19 = var9);
                                }
                            }
                            break;
                            }
                        }
                        }
                    }
                    (++var6);
                    }
                }
                if (var19) {
                    {
                    break;
                    }
                }
                if (((Controller_gamePad->buttonObj[var8]->Status & 1) != 0)) {
                    {
                    (var17 = Controller_gamePad->buttonObj[var8]);
                    (var17->Status &= (-2));
                    if (((Controller_gamePad->buttonObj[var8]->iKeepFrame >= 0) && (Controller_gamePad->buttonObj[var8]->iKeepFrame <= 5))) {
                        {
                        (Controller_gamePad->buttonObj[var8]->Key[2] = Controller_gamePad->buttonObj[var8]->KeyCode[0]);
                        }
                    } else if (((Controller_gamePad->buttonObj[var8]->iKeepFrame >= 6) && (Controller_gamePad->buttonObj[var8]->iKeepFrame <= 10))) {
                        {
                        (Controller_gamePad->buttonObj[var8]->Key[2] = Controller_gamePad->buttonObj[var8]->KeyCode[1]);
                        }
                    } else if (((Controller_gamePad->buttonObj[var8]->iKeepFrame >= 11) && (Controller_gamePad->buttonObj[var8]->iKeepFrame <= 15))) {
                        {
                        (Controller_gamePad->buttonObj[var8]->Key[2] = Controller_gamePad->buttonObj[var8]->KeyCode[2]);
                        }
                    } else if (((Controller_gamePad->buttonObj[var8]->iKeepFrame >= 16) && (Controller_gamePad->buttonObj[var8]->iKeepFrame <= 20))) {
                        {
                        (Controller_gamePad->buttonObj[var8]->Key[2] = Controller_gamePad->buttonObj[var8]->KeyCode[3]);
                        }
                    } else if ((Controller_gamePad->buttonObj[var8]->iKeepFrame >= 21)) {
                        {
                        (Controller_gamePad->buttonObj[var8]->Key[2] = Controller_gamePad->buttonObj[var8]->KeyCode[4]);
                        }
                    }
                    (Controller_gamePad->buttonObj[var8]->Key[0] = Controller_gamePad->buttonObj[var8]->Key[2]);
                    }
                }
                (Controller_gamePad->buttonObj[var8]->iKeepFrame = 0);
                (Controller_gamePad->buttonObj[var8]->PosRange[0] = (-65535));
                (Controller_gamePad->buttonObj[var8]->PosRange[1] = (-65535));
                break;
            case 7:
                (var20 = 0);
                while (true) {
                    {
                    (var18 = var19);
                    if ((var20 >= 10)) {
                        {
                        break;
                        }
                    }
                    if ((var1->ID[var20] >= 0)) {
                        {
                        (var19 = var11);
                        if ((Controller_gamePad->buttonObj[var8]->Pos[0] < var1->X[var20])) {
                            {
                            (var19 = var11);
                            if (((Controller_gamePad->buttonObj[var8]->Pos[0] + Controller_gamePad->buttonObj[var8]->Range[0]) > var1->X[var20])) {
                                {
                                (var19 = var11);
                                if ((Controller_gamePad->buttonObj[var8]->Pos[1] < var1->Y[var20])) {
                                    {
                                    (var19 = var11);
                                    if (((Controller_gamePad->buttonObj[var8]->Pos[1] + Controller_gamePad->buttonObj[var8]->Range[1]) > var1->Y[var20])) {
                                        {
                                        (var19 = true);
                                        }
                                    }
                                    }
                                }
                                }
                            }
                            }
                        }
                        switch (Controller_gamePad->buttonObj[var8]->Pross) {
                        case 0:
                            (var18 = var19);
                            if (var19) {
                                {
                                (Controller_gamePad->buttonObj[var8]->PosNow[0] = (-100));
                                (Controller_gamePad->buttonObj[var8]->PosNow[1] = (-100));
                                (Controller_gamePad->buttonObj[var8]->PosNow[0] = var1->X[var20]);
                                (Controller_gamePad->buttonObj[var8]->PosNow[1] = var1->Y[var20]);
                                (Controller_gamePad->buttonObj[var8]->Pross = 1);
                                (var17 = Controller_gamePad->buttonObj[var8]);
                                (var17->Status |= 1);
                                (var18 = var19);
                                }
                            }
                            goto J2C_BRK_2;
                        case 1:
                            (var18 = var19);
                            if (((Controller_gamePad->buttonObj[var8]->Status & 1) == 0)) {
                                {
                                (var18 = var19);
                                if ((var1->X[var20] < (Controller_gamePad->buttonObj[var8]->PosNow[0] + 10))) {
                                    {
                                    (var18 = var19);
                                    if ((var1->X[var20] > (Controller_gamePad->buttonObj[var8]->PosNow[0] - 10))) {
                                        {
                                        (var18 = var19);
                                        if ((var1->Y[var20] < (Controller_gamePad->buttonObj[var8]->PosNow[1] + 10))) {
                                            {
                                            (var18 = var19);
                                            if ((var1->Y[var20] > (Controller_gamePad->buttonObj[var8]->PosNow[1] - 10))) {
                                                {
                                                (Controller_gamePad->buttonObj[var8]->Key[2] = Controller_gamePad->buttonObj[var8]->KeyCode[0]);
                                                (var18 = var19);
                                                if (((Controller_gamePad->buttonObj[var8]->Status & 1) == 0)) {
                                                    {
                                                    (var17 = Controller_gamePad->buttonObj[var8]);
                                                    (var17->Status |= 1);
                                                    (Controller_gamePad->buttonObj[var8]->Key[0] = Controller_gamePad->buttonObj[var8]->KeyCode[0]);
                                                    (Controller_gamePad->buttonObj[var8]->iKeepFrame = 0);
                                                    (Controller_gamePad->buttonObj[var8]->Pross = 0);
                                                    (var18 = false);
                                                    }
                                                }
                                                }
                                            }
                                            }
                                        }
                                        }
                                    }
                                    }
                                }
                                }
                            }
                            goto J2C_BRK_2;
                        default:
                            (var18 = var19);
                            goto J2C_BRK_2;
                        }
                        }
                    }
                    (++var20);
                    }
                J2C_CONT_2:;
                }
                J2C_BRK_2:;
                if ((!var18)) {
                    {
                    if ((Controller_gamePad->buttonObj[var8]->Pross != 0)) {
                        {
                        (var17 = Controller_gamePad->buttonObj[var8]);
                        (++var17->iKeepFrame);
                        if ((Controller_gamePad->buttonObj[var8]->iKeepFrame > 10)) {
                            {
                            (Controller_gamePad->buttonObj[var8]->iKeepFrame = 0);
                            (Controller_gamePad->buttonObj[var8]->Pross = 0);
                            }
                        }
                        }
                    }
                    if (((Controller_gamePad->buttonObj[var8]->Status & 1) != 0)) {
                        {
                        (var17 = Controller_gamePad->buttonObj[var8]);
                        (var17->Status &= (-2));
                        (Controller_gamePad->buttonObj[var8]->Key[1] = Controller_gamePad->buttonObj[var8]->KeyCode[0]);
                        }
                    }
                    }
                }
            }
            }
        }
        }
    }
}

/* completo: 0 TODO */
void Controller_SetKeyCode(Controller *self, int32_t var1, int32_t var2, int32_t var3) {
    (Controller_gamePad->buttonObj[var1]->KeyCode[var2] = var3);
}

/* completo: 0 TODO */
void Controller_SetPad(Controller *self, int32_t var1, int32_t var2, int32_t var3, int32_t var4, int32_t var5) {
    (Controller_gamePad->buttonObj[var1]->Pos[0] = var2);
    (Controller_gamePad->buttonObj[var1]->Pos[1] = var3);
    if ((((((Controller_gamePad->buttonObj[var1]->Type != 5) && (Controller_gamePad->buttonObj[var1]->Type != 2)) && (Controller_gamePad->buttonObj[var1]->Type != 3)) && (Controller_gamePad->buttonObj[var1]->Type != 7)) && (Controller_gamePad->buttonObj[var1]->Type != 6))) {
        {
        (Controller_gamePad->buttonObj[var1]->Range[0] = (var4 >> 1));
        (Controller_gamePad->buttonObj[var1]->Range[1] = (var5 >> 1));
        }
    } else {
        {
        (Controller_gamePad->buttonObj[var1]->Range[0] = var4);
        (Controller_gamePad->buttonObj[var1]->Range[1] = var5);
        }
    }
    (Controller_gamePad->buttonObj[var1]->Status = 0);
    (Controller_gamePad->buttonObj[var1]->Key[0] = 0);
    (Controller_gamePad->buttonObj[var1]->Key[1] = 0);
    (Controller_gamePad->buttonObj[var1]->Key[2] = 0);
}

/* completo: 0 TODO */
void Controller_SetPad_Pos(Controller *self, int32_t var1, int32_t var2, int32_t var3) {
    (Controller_gamePad->buttonObj[var1]->Pos[0] = var2);
    (Controller_gamePad->buttonObj[var1]->Pos[1] = var3);
    (Controller_gamePad->buttonObj[var1]->Status = 0);
    (Controller_gamePad->buttonObj[var1]->Key[0] = 0);
    (Controller_gamePad->buttonObj[var1]->Key[1] = 0);
    (Controller_gamePad->buttonObj[var1]->Key[2] = 0);
}

/* completo: 0 TODO */
void Controller_SetSkipKey(Controller *self, int32_t var1, int32_t var2) {
    (Controller_gamePad->buttonObj[var1]->SkipKey = var2);
}

void Controller__clinit(void) {
    Controller_gamePad = NULL;
}

