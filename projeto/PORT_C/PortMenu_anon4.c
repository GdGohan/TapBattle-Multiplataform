/* j2c v4: PortMenu_anon4 */
#include "j2c_all.h"

void PortMenu_anon4___init(PortMenu_anon4 *self) {
    if (!self) return;
}

PortMenu_anon4 *PortMenu_anon4_new(bool j2c_cap_card, double j2c_cap_cost, Context * j2c_cap_ctx, const char * j2c_cap_desc, int32_t j2c_cap_id, const char * j2c_cap_name, bool j2c_cap_owned) {
    PortMenu_anon4 *self = (PortMenu_anon4 *)J2C_OBJECT_CALLOC(1, sizeof(PortMenu_anon4));
    if (!self) return NULL;
    self->__cls = PortMenu_anon4_CLSID;
    self->card = j2c_cap_card;
    self->cost = j2c_cap_cost;
    self->ctx = j2c_cap_ctx;
    self->desc = J2C_strkeep(j2c_cap_desc);
    self->id = j2c_cap_id;
    self->name = J2C_strkeep(j2c_cap_name);
    self->owned = j2c_cap_owned;
    PortMenu_anon4___init(self);
    return self;
}

/* completo: 0 TODO */
void PortMenu_anon4_run(PortMenu_anon4 *self) {
    if ((!self->owned)) {
        PortMenu_confirm(self->ctx, self->card, self->id, self->name, self->desc, self->cost);
    }
}

