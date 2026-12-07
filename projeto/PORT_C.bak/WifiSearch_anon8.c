/* j2c v4: WifiSearch_anon8 */
#include "j2c_all.h"

void WifiSearch_anon8___init(WifiSearch_anon8 *self) {
    if (!self) return;
}

WifiSearch_anon8 *WifiSearch_anon8_new(WifiSearch *j2c_outer) {
    WifiSearch_anon8 *self = (WifiSearch_anon8 *)J2C_OBJECT_CALLOC(1, sizeof(WifiSearch_anon8));
    if (!self) return NULL;
    self->__cls = WifiSearch_anon8_CLSID;
    self->j2c_outer = j2c_outer;
    WifiSearch_anon8___init(self);
    return self;
}

/* completo: 0 TODO */
void WifiSearch_anon8_onClick(WifiSearch_anon8 *self, DialogInterface * dialog, int32_t which) {
    WifiSearch_ServerStart(self->j2c_outer, self->j2c_outer->mContext, self->j2c_outer->port);
    j2c_virt_dismiss_0((void *)(dialog));
}

