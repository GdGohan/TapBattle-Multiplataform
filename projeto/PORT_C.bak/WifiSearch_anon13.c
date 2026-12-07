/* j2c v4: WifiSearch_anon13 */
#include "j2c_all.h"

void WifiSearch_anon13___init(WifiSearch_anon13 *self) {
    if (!self) return;
}

WifiSearch_anon13 *WifiSearch_anon13_new(WifiSearch *j2c_outer) {
    WifiSearch_anon13 *self = (WifiSearch_anon13 *)J2C_OBJECT_CALLOC(1, sizeof(WifiSearch_anon13));
    if (!self) return NULL;
    self->__cls = WifiSearch_anon13_CLSID;
    self->j2c_outer = j2c_outer;
    WifiSearch_anon13___init(self);
    return self;
}

/* completo: 0 TODO */
void WifiSearch_anon13_onCancel(WifiSearch_anon13 *self, DialogInterface * dialog) {
    (self->j2c_outer->bDeviceSearch = false);
    View_setEnabled(self->j2c_outer->cancelBtn, true);
    View_setEnabled(self->j2c_outer->retryBtn, true);
}

