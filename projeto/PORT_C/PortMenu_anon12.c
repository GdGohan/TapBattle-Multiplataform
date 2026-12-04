/* j2c v4: PortMenu_anon12 */
#include "j2c_all.h"

void PortMenu_anon12___init(PortMenu_anon12 *self) {
    if (!self) return;
}

PortMenu_anon12 *PortMenu_anon12_new(void) {
    PortMenu_anon12 *self = (PortMenu_anon12 *)J2C_OBJECT_CALLOC(1, sizeof(PortMenu_anon12));
    if (!self) return NULL;
    self->__cls = PortMenu_anon12_CLSID;
    PortMenu_anon12___init(self);
    return self;
}

/* completo: 0 TODO */
void PortMenu_anon12_run(PortMenu_anon12 *self) {
    OnlineStore_showCatalog();
}

