/* j2c v4: WifiSearch_anon9 */
#include "j2c_all.h"

void WifiSearch_anon9___init(WifiSearch_anon9 *self) {
    if (!self) return;
}

WifiSearch_anon9 *WifiSearch_anon9_new(WifiSearch *j2c_outer) {
    WifiSearch_anon9 *self = (WifiSearch_anon9 *)J2C_OBJECT_CALLOC(1, sizeof(WifiSearch_anon9));
    if (!self) return NULL;
    self->__cls = WifiSearch_anon9_CLSID;
    self->j2c_outer = j2c_outer;
    WifiSearch_anon9___init(self);
    return self;
}

/* completo: 0 TODO */
void WifiSearch_anon9_onClick(WifiSearch_anon9 *self, DialogInterface * dialog, int32_t which) {
    WifiSearch_server(self->j2c_outer);
    j2c_virt_dismiss_0((void *)(dialog));
}

