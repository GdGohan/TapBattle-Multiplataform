/* j2c v4: PortMenu_anon5 */
#include "j2c_all.h"

void PortMenu_anon5___init(PortMenu_anon5 *self) {
    if (!self) return;
}

PortMenu_anon5 *PortMenu_anon5_new(bool j2c_cap_card, double j2c_cap_cost, int32_t j2c_cap_id) {
    PortMenu_anon5 *self = (PortMenu_anon5 *)J2C_OBJECT_CALLOC(1, sizeof(PortMenu_anon5));
    if (!self) return NULL;
    self->__cls = PortMenu_anon5_CLSID;
    self->card = j2c_cap_card;
    self->cost = j2c_cap_cost;
    self->id = j2c_cap_id;
    PortMenu_anon5___init(self);
    return self;
}

/* completo: 0 TODO */
void PortMenu_anon5_run(PortMenu_anon5 *self) {
    PortMenu_buy(self->card, self->id, self->cost);
    PortMenu_store();
}

