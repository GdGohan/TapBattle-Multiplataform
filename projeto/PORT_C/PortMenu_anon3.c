/* j2c v4: PortMenu_anon3 */
#include "j2c_all.h"

void PortMenu_anon3___init(PortMenu_anon3 *self) {
    if (!self) return;
}

PortMenu_anon3 *PortMenu_anon3_new(void) {
    PortMenu_anon3 *self = (PortMenu_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(PortMenu_anon3));
    if (!self) return NULL;
    self->__cls = PortMenu_anon3_CLSID;
    PortMenu_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void PortMenu_anon3_run(PortMenu_anon3 *self) {
    OnlineStore_showCatalog();
}

