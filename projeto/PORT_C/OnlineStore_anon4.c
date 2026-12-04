/* j2c v4: OnlineStore_anon4 */
#include "j2c_all.h"

void OnlineStore_anon4___init(OnlineStore_anon4 *self) {
    if (!self) return;
}

OnlineStore_anon4 *OnlineStore_anon4_new(Mod * j2c_cap_m) {
    OnlineStore_anon4 *self = (OnlineStore_anon4 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStore_anon4));
    if (!self) return NULL;
    self->__cls = OnlineStore_anon4_CLSID;
    self->m = j2c_cap_m;
    OnlineStore_anon4___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStore_anon4_run(OnlineStore_anon4 *self) {
    OnlineStore_showMod(self->m, false);
    OnlineStore_loadPicture(self->m);
}

