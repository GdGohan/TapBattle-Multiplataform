/* j2c v4: PortMenu_anon17 */
#include "j2c_all.h"

void PortMenu_anon17___init(PortMenu_anon17 *self) {
    if (!self) return;
}

PortMenu_anon17 *PortMenu_anon17_new(bool j2c_cap_card, double j2c_cap_cost, int32_t j2c_cap_id) {
    PortMenu_anon17 *self = (PortMenu_anon17 *)J2C_OBJECT_CALLOC(1, sizeof(PortMenu_anon17));
    if (!self) return NULL;
    self->__cls = PortMenu_anon17_CLSID;
    self->card = j2c_cap_card;
    self->cost = j2c_cap_cost;
    self->id = j2c_cap_id;
    PortMenu_anon17___init(self);
    return self;
}

/* completo: 0 TODO */
void PortMenu_anon17_onClick(PortMenu_anon17 *self, DialogInterface * dialog, int32_t which) {
    PortMenu_buy(self->card, self->id, self->cost);
    PortMenu_store();
}

