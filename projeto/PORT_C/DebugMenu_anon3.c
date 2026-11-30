/* j2c v4: DebugMenu_anon3 */
#include "j2c_all.h"

void DebugMenu_anon3___init(DebugMenu_anon3 *self) {
    if (!self) return;
}

DebugMenu_anon3 *DebugMenu_anon3_new(Button * j2c_cap_fc) {
    DebugMenu_anon3 *self = (DebugMenu_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(DebugMenu_anon3));
    if (!self) return NULL;
    self->__cls = DebugMenu_anon3_CLSID;
    self->fc = j2c_cap_fc;
    DebugMenu_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void DebugMenu_anon3_onClick(DebugMenu_anon3 *self, View * v) {
    (TCBManajer_iCameraLock = (((TCBManajer_iCameraLock + 2) % 8) - 1));
    TextView_setText(self->fc, J2C_concat("Camera lock: ", Str_valueOfI((int32_t)(TCBManajer_iCameraLock))));
}

