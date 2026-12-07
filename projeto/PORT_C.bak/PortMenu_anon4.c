/* j2c v4: PortMenu_anon4 */
#include "j2c_all.h"

void PortMenu_anon4___init(PortMenu_anon4 *self) {
    if (!self) return;
}

PortMenu_anon4 *PortMenu_anon4_new(Runnable * j2c_cap_action) {
    PortMenu_anon4 *self = (PortMenu_anon4 *)J2C_OBJECT_CALLOC(1, sizeof(PortMenu_anon4));
    if (!self) return NULL;
    self->__cls = PortMenu_anon4_CLSID;
    self->action = j2c_cap_action;
    PortMenu_anon4___init(self);
    return self;
}

/* completo: 0 TODO */
void PortMenu_anon4_onClick(PortMenu_anon4 *self, View * v) {
    j2c_virt_run_0((void *)(self->action));
}

