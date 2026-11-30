/* j2c v4: ButtonObject */
#include "j2c_all.h"

void ButtonObject___init(ButtonObject *self, Controller * var1) {
    if (!self) return;
    (self->this$0 = var1);
    (self->Pos = J2C_NEWARR(int32_t, 2));
    (self->PosNow = J2C_NEWARR(int32_t, 2));
    (self->PosRange = J2C_NEWARR(int32_t, 2));
    (self->Range = J2C_NEWARR(int32_t, 2));
    (self->Key = J2C_NEWARR(int32_t, 3));
    (self->OldKey = J2C_NEWARR(int32_t, 3));
    (self->KeyCode = J2C_NEWARR(int32_t, 6));
    (self->Work = J2C_NEWARR(int32_t, 2));
    ButtonObject_clear(self);
}

ButtonObject *ButtonObject_new(Controller *j2c_outer, Controller * var1) {
    ButtonObject *self = (ButtonObject *)J2C_OBJECT_CALLOC(1, sizeof(ButtonObject));
    if (!self) return NULL;
    self->__cls = ButtonObject_CLSID;
    self->j2c_outer = j2c_outer;
    ButtonObject___init(self, var1);
    return self;
}

/* completo: 0 TODO */
void ButtonObject_clear(ButtonObject *self) {
    (self->Status = 0);
    (self->GestureDirection = 0);
    (self->Counter = 0);
    int32_t var1;
    for ((var1 = 0); (var1 < 2); (++var1)) {
        {
        (self->Pos[var1] = 0);
        (self->PosNow[var1] = 0);
        (self->PosRange[var1] = 0);
        (self->Range[var1] = 0);
        (self->Work[var1] = 0);
        }
    }
    (self->Type = 0);
    for ((var1 = 0); (var1 < 3); (++var1)) {
        {
        (self->Key[var1] = 0);
        (self->OldKey[var1] = 0);
        }
    }
    (self->Angle = 0);
    (self->StickRange = 0.0f);
    for ((var1 = 0); (var1 < 6); (++var1)) {
        {
        (self->KeyCode[var1] = 0);
        }
    }
    (self->SkipKey = 0);
    (self->iKeepFrame = 0);
    (self->iTouchCount = 0);
    (self->Pross = 0);
    (self->Speed = 0);
}

