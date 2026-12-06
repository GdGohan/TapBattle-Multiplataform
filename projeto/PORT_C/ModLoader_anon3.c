/* j2c v4: ModLoader_anon3 */
#include "j2c_all.h"

void ModLoader_anon3___init(ModLoader_anon3 *self) {
    if (!self) return;
}

ModLoader_anon3 *ModLoader_anon3_new(Runnable * j2c_cap_action) {
    ModLoader_anon3 *self = (ModLoader_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(ModLoader_anon3));
    if (!self) return NULL;
    self->__cls = ModLoader_anon3_CLSID;
    self->action = j2c_cap_action;
    ModLoader_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void ModLoader_anon3_onClick(ModLoader_anon3 *self, View * v) {
    j2c_virt_run_0((void *)(self->action));
}

