/* j2c v4: PortMenu_anon15 */
#include "j2c_all.h"

void PortMenu_anon15___init(PortMenu_anon15 *self) {
    if (!self) return;
}

PortMenu_anon15 *PortMenu_anon15_new(void) {
    PortMenu_anon15 *self = (PortMenu_anon15 *)J2C_OBJECT_CALLOC(1, sizeof(PortMenu_anon15));
    if (!self) return NULL;
    self->__cls = PortMenu_anon15_CLSID;
    PortMenu_anon15___init(self);
    return self;
}

/* completo: 0 TODO */
void PortMenu_anon15_run(PortMenu_anon15 *self) {
    PortMenu_leaveMenu();
}

