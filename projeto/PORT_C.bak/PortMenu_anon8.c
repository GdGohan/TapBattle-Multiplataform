/* j2c v4: PortMenu_anon8 */
#include "j2c_all.h"

void PortMenu_anon8___init(PortMenu_anon8 *self) {
    if (!self) return;
}

PortMenu_anon8 *PortMenu_anon8_new(Context * j2c_cap_ctx, const char * j2c_cap_name, TextView * * j2c_cap_self) {
    PortMenu_anon8 *self = (PortMenu_anon8 *)J2C_OBJECT_CALLOC(1, sizeof(PortMenu_anon8));
    if (!self) return NULL;
    self->__cls = PortMenu_anon8_CLSID;
    self->ctx = j2c_cap_ctx;
    self->name = J2C_strkeep(j2c_cap_name);
    self->self = j2c_cap_self;
    PortMenu_anon8___init(self);
    return self;
}

/* completo: 0 TODO */
void PortMenu_anon8_onClick(PortMenu_anon8 *self, View * v) {
    PortMenu_playSong(self->ctx, self->name, self->self[0]);
}

