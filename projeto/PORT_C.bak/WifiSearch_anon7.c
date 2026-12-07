/* j2c v4: WifiSearch_anon7 */
#include "j2c_all.h"

void WifiSearch_anon7___init(WifiSearch_anon7 *self) {
    if (!self) return;
}

WifiSearch_anon7 *WifiSearch_anon7_new(WifiSearch *j2c_outer) {
    WifiSearch_anon7 *self = (WifiSearch_anon7 *)J2C_OBJECT_CALLOC(1, sizeof(WifiSearch_anon7));
    if (!self) return NULL;
    self->__cls = WifiSearch_anon7_CLSID;
    self->j2c_outer = j2c_outer;
    WifiSearch_anon7___init(self);
    return self;
}

/* completo: 0 TODO */
void WifiSearch_anon7_onClick(WifiSearch_anon7 *self, DialogInterface * dialog, int32_t which) {
    (Utility_cm = OnlineManajer_new());
    WifiSearch_setServer(self->j2c_outer);
    j2c_virt_dismiss_0((void *)(dialog));
}

