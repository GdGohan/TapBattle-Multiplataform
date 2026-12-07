/* j2c v4: WifiSearch_anon14 */
#include "j2c_all.h"

void WifiSearch_anon14___init(WifiSearch_anon14 *self) {
    if (!self) return;
}

WifiSearch_anon14 *WifiSearch_anon14_new(WifiSearch *j2c_outer) {
    WifiSearch_anon14 *self = (WifiSearch_anon14 *)J2C_OBJECT_CALLOC(1, sizeof(WifiSearch_anon14));
    if (!self) return NULL;
    self->__cls = WifiSearch_anon14_CLSID;
    self->j2c_outer = j2c_outer;
    WifiSearch_anon14___init(self);
    return self;
}

/* completo: 0 TODO */
void WifiSearch_anon14_onClick(WifiSearch_anon14 *self, DialogInterface * dialog, int32_t which) {
    WifiSearch_scanNetworkDevices(self->j2c_outer);
    j2c_virt_dismiss_0((void *)(dialog));
}

