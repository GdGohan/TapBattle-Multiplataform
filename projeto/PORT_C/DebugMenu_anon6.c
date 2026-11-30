/* j2c v4: DebugMenu_anon6 */
#include "j2c_all.h"

void DebugMenu_anon6___init(DebugMenu_anon6 *self) {
    if (!self) return;
}

DebugMenu_anon6 *DebugMenu_anon6_new(void) {
    DebugMenu_anon6 *self = (DebugMenu_anon6 *)J2C_OBJECT_CALLOC(1, sizeof(DebugMenu_anon6));
    if (!self) return NULL;
    self->__cls = DebugMenu_anon6_CLSID;
    DebugMenu_anon6___init(self);
    return self;
}

/* completo: 0 TODO */
void DebugMenu_anon6_onClick(DebugMenu_anon6 *self, View * v) {
    DebugMenu_hideDebugDialog();
}

