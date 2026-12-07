/* j2c v4: PortMenu_anon16 */
#include "j2c_all.h"

void PortMenu_anon16___init(PortMenu_anon16 *self) {
    if (!self) return;
}

PortMenu_anon16 *PortMenu_anon16_new(bool j2c_cap_card, double j2c_cap_cost, Context * j2c_cap_ctx, const char * j2c_cap_desc, int32_t j2c_cap_id, const char * j2c_cap_name) {
    PortMenu_anon16 *self = (PortMenu_anon16 *)J2C_OBJECT_CALLOC(1, sizeof(PortMenu_anon16));
    if (!self) return NULL;
    self->__cls = PortMenu_anon16_CLSID;
    self->card = j2c_cap_card;
    self->cost = j2c_cap_cost;
    self->ctx = j2c_cap_ctx;
    self->desc = J2C_strkeep(j2c_cap_desc);
    self->id = j2c_cap_id;
    self->name = J2C_strkeep(j2c_cap_name);
    PortMenu_anon16___init(self);
    return self;
}

/* completo: 0 TODO */
void PortMenu_anon16_onClick(PortMenu_anon16 *self, View * v) {
    PortMenu_confirm(self->ctx, self->card, self->id, self->name, self->desc, self->cost);
}

