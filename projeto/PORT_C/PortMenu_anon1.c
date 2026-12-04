/* j2c v4: PortMenu_anon1 */
#include "j2c_all.h"

void PortMenu_anon1___init(PortMenu_anon1 *self) {
    if (!self) return;
}

PortMenu_anon1 *PortMenu_anon1_new(Context * j2c_cap_ctx, const char * j2c_cap_name, TextView * * j2c_cap_self) {
    PortMenu_anon1 *self = (PortMenu_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(PortMenu_anon1));
    if (!self) return NULL;
    self->__cls = PortMenu_anon1_CLSID;
    self->ctx = j2c_cap_ctx;
    self->name = J2C_strkeep(j2c_cap_name);
    self->self = j2c_cap_self;
    PortMenu_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void PortMenu_anon1_run(PortMenu_anon1 *self) {
    PortMenu_playSong(self->ctx, self->name, self->self[0]);
}

