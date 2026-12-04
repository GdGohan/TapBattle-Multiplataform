/* j2c v4: OnlineStore_anon5 */
#include "j2c_all.h"

void OnlineStore_anon5___init(OnlineStore_anon5 *self) {
    if (!self) return;
}

OnlineStore_anon5 *OnlineStore_anon5_new(Mod * j2c_cap_m) {
    OnlineStore_anon5 *self = (OnlineStore_anon5 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStore_anon5));
    if (!self) return NULL;
    self->__cls = OnlineStore_anon5_CLSID;
    self->m = j2c_cap_m;
    OnlineStore_anon5___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStore_anon5_run(OnlineStore_anon5 *self) {
    OnlineStore_showMod(self->m, true);
}

