/* j2c v4: WifiSearch_anon3 */
#include "j2c_all.h"

void WifiSearch_anon3___init(WifiSearch_anon3 *self) {
    if (!self) return;
}

WifiSearch_anon3 *WifiSearch_anon3_new(WifiSearch *j2c_outer, OnIPSelectedListener * j2c_cap_listener) {
    WifiSearch_anon3 *self = (WifiSearch_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(WifiSearch_anon3));
    if (!self) return NULL;
    self->__cls = WifiSearch_anon3_CLSID;
    self->j2c_outer = j2c_outer;
    self->listener = j2c_cap_listener;
    WifiSearch_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void WifiSearch_anon3_onClick(WifiSearch_anon3 *self, DialogInterface * dialog, int32_t which) {
    j2c_virt_onIPSelected_1((void *)(self->listener), NULL);
}

