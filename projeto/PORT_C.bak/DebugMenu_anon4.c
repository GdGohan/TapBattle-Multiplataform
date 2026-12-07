/* j2c v4: DebugMenu_anon4 */
#include "j2c_all.h"

void DebugMenu_anon4___init(DebugMenu_anon4 *self) {
    if (!self) return;
}

DebugMenu_anon4 *DebugMenu_anon4_new(Button * j2c_cap_cp) {
    DebugMenu_anon4 *self = (DebugMenu_anon4 *)J2C_OBJECT_CALLOC(1, sizeof(DebugMenu_anon4));
    if (!self) return NULL;
    self->__cls = DebugMenu_anon4_CLSID;
    self->cp = j2c_cap_cp;
    DebugMenu_anon4___init(self);
    return self;
}

/* completo: 0 TODO */
void DebugMenu_anon4_onClick(DebugMenu_anon4 *self, View * v) {
    (TCBManajer__cameraPrio = ((TCBManajer__cameraPrio + 1) % 4));
    TextView_setText(self->cp, J2C_concat("Camera prio: ", Str_valueOfI((int32_t)(TCBManajer__cameraPrio))));
}

