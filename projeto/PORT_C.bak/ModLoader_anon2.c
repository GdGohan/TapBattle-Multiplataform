/* j2c v4: ModLoader_anon2 */
#include "j2c_all.h"

void ModLoader_anon2___init(ModLoader_anon2 *self) {
    if (!self) return;
}

ModLoader_anon2 *ModLoader_anon2_new(Context * j2c_cap_ctx, ModEntry * j2c_cap_m, Runnable * j2c_cap_then) {
    ModLoader_anon2 *self = (ModLoader_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(ModLoader_anon2));
    if (!self) return NULL;
    self->__cls = ModLoader_anon2_CLSID;
    self->ctx = j2c_cap_ctx;
    self->m = j2c_cap_m;
    self->then = j2c_cap_then;
    ModLoader_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void ModLoader_anon2_run(ModLoader_anon2 *self) {
    ModLoader_pick(self->ctx, self->m, self->then);
}

