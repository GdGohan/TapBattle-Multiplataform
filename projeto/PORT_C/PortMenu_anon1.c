/* j2c v4: PortMenu_anon1 */
#include "j2c_all.h"

void PortMenu_anon1___init(PortMenu_anon1 *self) {
    if (!self) return;
}

PortMenu_anon1 *PortMenu_anon1_new(void) {
    PortMenu_anon1 *self = (PortMenu_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(PortMenu_anon1));
    if (!self) return NULL;
    self->__cls = PortMenu_anon1_CLSID;
    PortMenu_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void PortMenu_anon1_run(PortMenu_anon1 *self) {
    PortMenu_musicList();
}

