/* j2c v4: WifiSearch_anon2 */
#include "j2c_all.h"

void WifiSearch_anon2___init(WifiSearch_anon2 *self) {
    if (!self) return;
}

WifiSearch_anon2 *WifiSearch_anon2_new(WifiSearch *j2c_outer, OnIPSelectedListener * j2c_cap_listener, J2CList * j2c_cap_validIPs) {
    WifiSearch_anon2 *self = (WifiSearch_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(WifiSearch_anon2));
    if (!self) return NULL;
    self->__cls = WifiSearch_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    self->listener = j2c_cap_listener;
    self->validIPs = j2c_cap_validIPs;
    WifiSearch_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void WifiSearch_anon2_onClick(WifiSearch_anon2 *self, DialogInterface * dialog, int32_t which) {
    j2c_virt_onIPSelected_1((void *)(self->listener), ((InetAddress *)(J2CList_get(self->validIPs, which))));
}

