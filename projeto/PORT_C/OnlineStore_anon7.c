/* j2c v4: OnlineStore_anon7 */
#include "j2c_all.h"

void OnlineStore_anon7___init(OnlineStore_anon7 *self) {
    if (!self) return;
}

OnlineStore_anon7 *OnlineStore_anon7_new(Mod * j2c_cap_m) {
    OnlineStore_anon7 *self = (OnlineStore_anon7 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStore_anon7));
    if (!self) return NULL;
    self->__cls = OnlineStore_anon7_CLSID;
    self->m = j2c_cap_m;
    OnlineStore_anon7___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStore_anon7_run(OnlineStore_anon7 *self) {
    OnlineStore_install(self->m, OnlineStore_installTarget(self->m), 1);
}

