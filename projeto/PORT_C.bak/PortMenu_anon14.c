/* j2c v4: PortMenu_anon14 */
#include "j2c_all.h"

void PortMenu_anon14___init(PortMenu_anon14 *self) {
    if (!self) return;
}

PortMenu_anon14 *PortMenu_anon14_new(void) {
    PortMenu_anon14 *self = (PortMenu_anon14 *)J2C_OBJECT_CALLOC(1, sizeof(PortMenu_anon14));
    if (!self) return NULL;
    self->__cls = PortMenu_anon14_CLSID;
    PortMenu_anon14___init(self);
    return self;
}

/* completo: 0 TODO */
void PortMenu_anon14_run(PortMenu_anon14 *self) {
    PortMenu_leaveMenu();
}

