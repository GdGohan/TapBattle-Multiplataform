/* j2c v4: WifiSearch_anon4 */
#include "j2c_all.h"

void WifiSearch_anon4___init(WifiSearch_anon4 *self) {
    if (!self) return;
}

WifiSearch_anon4 *WifiSearch_anon4_new(WifiSearch *j2c_outer, J2CList * j2c_cap_devices) {
    WifiSearch_anon4 *self = (WifiSearch_anon4 *)J2C_OBJECT_CALLOC(1, sizeof(WifiSearch_anon4));
    if (!self) return NULL;
    self->__cls = WifiSearch_anon4_CLSID;
    self->j2c_outer = j2c_outer;
    self->devices = j2c_cap_devices;
    WifiSearch_anon4___init(self);
    return self;
}

/* completo: 0 TODO */
void WifiSearch_anon4_onClick(WifiSearch_anon4 *self, DialogInterface * dialog, int32_t which) {
    const char * selectedIp = ((const char *)(J2CList_get(self->devices, which)));
    WifiSearch_connectToDevice(self->j2c_outer, selectedIp);
}

