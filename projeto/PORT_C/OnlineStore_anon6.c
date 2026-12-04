/* j2c v4: OnlineStore_anon6 */
#include "j2c_all.h"

void OnlineStore_anon6___init(OnlineStore_anon6 *self) {
    if (!self) return;
}

OnlineStore_anon6 *OnlineStore_anon6_new(Mod * j2c_cap_m) {
    OnlineStore_anon6 *self = (OnlineStore_anon6 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStore_anon6));
    if (!self) return NULL;
    self->__cls = OnlineStore_anon6_CLSID;
    self->m = j2c_cap_m;
    OnlineStore_anon6___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStore_anon6_onClick(OnlineStore_anon6 *self, View * v) {
    NetFile_netCancel();
    OnlineStore_showMod(self->m);
}

