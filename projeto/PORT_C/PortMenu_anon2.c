/* j2c v4: PortMenu_anon2 */
#include "j2c_all.h"

void PortMenu_anon2___init(PortMenu_anon2 *self) {
    if (!self) return;
}

PortMenu_anon2 *PortMenu_anon2_new(void) {
    PortMenu_anon2 *self = (PortMenu_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(PortMenu_anon2));
    if (!self) return NULL;
    self->__cls = PortMenu_anon2_CLSID;
    PortMenu_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void PortMenu_anon2_run(PortMenu_anon2 *self) {
    PortMenu_takeBonus();
    PortMenu_store();
}

