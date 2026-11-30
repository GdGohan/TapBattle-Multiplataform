/* j2c v4: WifiSearch_anon15 */
#include "j2c_all.h"

void WifiSearch_anon15___init(WifiSearch_anon15 *self) {
    if (!self) return;
}

WifiSearch_anon15 *WifiSearch_anon15_new(WifiSearch *j2c_outer) {
    WifiSearch_anon15 *self = (WifiSearch_anon15 *)J2C_OBJECT_CALLOC(1, sizeof(WifiSearch_anon15));
    if (!self) return NULL;
    self->__cls = WifiSearch_anon15_CLSID;
    self->j2c_outer = j2c_outer;
    WifiSearch_anon15___init(self);
    return self;
}

/* completo: 0 TODO */
void WifiSearch_anon15_onClick(WifiSearch_anon15 *self, DialogInterface * dialog, int32_t which) {
    WifiSearch_showIpInputDialog(self->j2c_outer);
    j2c_virt_dismiss_0((void *)(dialog));
}

