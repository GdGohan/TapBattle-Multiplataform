/* j2c v4: PortMenu_anon11 */
#include "j2c_all.h"

void PortMenu_anon11___init(PortMenu_anon11 *self) {
    if (!self) return;
}

PortMenu_anon11 *PortMenu_anon11_new(Runnable * j2c_cap_action) {
    PortMenu_anon11 *self = (PortMenu_anon11 *)J2C_OBJECT_CALLOC(1, sizeof(PortMenu_anon11));
    if (!self) return NULL;
    self->__cls = PortMenu_anon11_CLSID;
    self->action = j2c_cap_action;
    PortMenu_anon11___init(self);
    return self;
}

/* completo: 0 TODO */
void PortMenu_anon11_onClick(PortMenu_anon11 *self, View * v) {
    j2c_virt_run_0((void *)(self->action));
}

