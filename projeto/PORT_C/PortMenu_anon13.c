/* j2c v4: PortMenu_anon13 */
#include "j2c_all.h"

void PortMenu_anon13___init(PortMenu_anon13 *self) {
    if (!self) return;
}

PortMenu_anon13 *PortMenu_anon13_new(void) {
    PortMenu_anon13 *self = (PortMenu_anon13 *)J2C_OBJECT_CALLOC(1, sizeof(PortMenu_anon13));
    if (!self) return NULL;
    self->__cls = PortMenu_anon13_CLSID;
    PortMenu_anon13___init(self);
    return self;
}

/* completo: 0 TODO */
void PortMenu_anon13_run(PortMenu_anon13 *self) {
    if (PortMenu_bonusTaken()) {
        {
        Utility_showToast__1("Daily bonus already collected!");
        return;
        }
    }
    PortMenu_takeBonus();
    PortMenu_store();
    Utility_showToast__1("Daily bonus collected: 0.2 Zeni!");
}

