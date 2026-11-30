/* j2c v4: WifiSearch_anon6 */
#include "j2c_all.h"

void WifiSearch_anon6___init(WifiSearch_anon6 *self) {
    if (!self) return;
}

WifiSearch_anon6 *WifiSearch_anon6_new(WifiSearch *j2c_outer) {
    WifiSearch_anon6 *self = (WifiSearch_anon6 *)J2C_OBJECT_CALLOC(1, sizeof(WifiSearch_anon6));
    if (!self) return NULL;
    self->__cls = WifiSearch_anon6_CLSID;
    self->j2c_outer = j2c_outer;
    WifiSearch_anon6___init(self);
    return self;
}

/* completo: 0 TODO */
void WifiSearch_anon6_onClick(WifiSearch_anon6 *self, DialogInterface * dialog, int32_t which) {
    (Utility_cm = ConnectionManajer_new());
    WifiSearch_reqDiscoverable2(self->j2c_outer);
    j2c_virt_dismiss_0((void *)(dialog));
}

