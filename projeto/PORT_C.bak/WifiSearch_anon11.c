/* j2c v4: WifiSearch_anon11 */
#include "j2c_all.h"

void WifiSearch_anon11___init(WifiSearch_anon11 *self) {
    if (!self) return;
}

WifiSearch_anon11 *WifiSearch_anon11_new(WifiSearch *j2c_outer) {
    WifiSearch_anon11 *self = (WifiSearch_anon11 *)J2C_OBJECT_CALLOC(1, sizeof(WifiSearch_anon11));
    if (!self) return NULL;
    self->__cls = WifiSearch_anon11_CLSID;
    self->j2c_outer = j2c_outer;
    WifiSearch_anon11___init(self);
    return self;
}

/* completo: 0 TODO */
void WifiSearch_anon11_onClick(WifiSearch_anon11 *self, DialogInterface * dialog, int32_t which) {
    j2c_virt_cancel_0((void *)(dialog));
    (self->j2c_outer->bDeviceSearch = false);
    View_setEnabled(self->j2c_outer->cancelBtn, true);
    View_setEnabled(self->j2c_outer->retryBtn, true);
}

