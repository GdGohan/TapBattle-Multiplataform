/* j2c v4: PortMenu_anon8 */
#include "j2c_all.h"

void PortMenu_anon8___init(PortMenu_anon8 *self) {
    if (!self) return;
}

PortMenu_anon8 *PortMenu_anon8_new(void) {
    PortMenu_anon8 *self = (PortMenu_anon8 *)J2C_OBJECT_CALLOC(1, sizeof(PortMenu_anon8));
    if (!self) return NULL;
    self->__cls = PortMenu_anon8_CLSID;
    PortMenu_anon8___init(self);
    return self;
}

/* completo: 0 TODO */
void PortMenu_anon8_run(PortMenu_anon8 *self) {
    PortMenu_leaveMenu();
}

