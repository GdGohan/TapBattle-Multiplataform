/* j2c v4: OnlineStore_anon10 */
#include "j2c_all.h"

void OnlineStore_anon10___init(OnlineStore_anon10 *self) {
    if (!self) return;
}

OnlineStore_anon10 *OnlineStore_anon10_new(Mod * j2c_cap_m, int32_t j2c_cap_part, int32_t j2c_cap_target) {
    OnlineStore_anon10 *self = (OnlineStore_anon10 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStore_anon10));
    if (!self) return NULL;
    self->__cls = OnlineStore_anon10_CLSID;
    self->m = j2c_cap_m;
    self->part = j2c_cap_part;
    self->target = j2c_cap_target;
    OnlineStore_anon10___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStore_anon10_run(OnlineStore_anon10 *self) {
    OnlineStore_install(self->m, self->target, (self->part + 1));
}

