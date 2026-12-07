/* j2c v4: PortMenu_anon5 */
#include "j2c_all.h"

void PortMenu_anon5___init(PortMenu_anon5 *self) {
    if (!self) return;
}

PortMenu_anon5 *PortMenu_anon5_new(Context * j2c_cap_ctx, const char * j2c_cap_name, Button * * j2c_cap_self) {
    PortMenu_anon5 *self = (PortMenu_anon5 *)J2C_OBJECT_CALLOC(1, sizeof(PortMenu_anon5));
    if (!self) return NULL;
    self->__cls = PortMenu_anon5_CLSID;
    self->ctx = j2c_cap_ctx;
    self->name = J2C_strkeep(j2c_cap_name);
    self->self = j2c_cap_self;
    PortMenu_anon5___init(self);
    return self;
}

/* completo: 0 TODO */
void PortMenu_anon5_run(PortMenu_anon5 *self) {
    PortMenu_playSong(self->ctx, self->name, self->self[0]);
}

