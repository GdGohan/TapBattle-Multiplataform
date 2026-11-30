/* j2c v4: WifiSearch_anon16 */
#include "j2c_all.h"

void WifiSearch_anon16___init(WifiSearch_anon16 *self) {
    if (!self) return;
}

WifiSearch_anon16 *WifiSearch_anon16_new(WifiSearch *j2c_outer, EditText * j2c_cap_input) {
    WifiSearch_anon16 *self = (WifiSearch_anon16 *)J2C_OBJECT_CALLOC(1, sizeof(WifiSearch_anon16));
    if (!self) return NULL;
    self->__cls = WifiSearch_anon16_CLSID;
    self->j2c_outer = j2c_outer;
    self->input = j2c_cap_input;
    WifiSearch_anon16___init(self);
    return self;
}

/* parcial: 2 TODO */
void WifiSearch_anon16_onClick(WifiSearch_anon16 *self, DialogInterface * dialog, int32_t which) {
    const char * ip = J2C_TODO("metodo de objeto sem tipo", "toString");
    WifiSearch_connectToDevice(self->j2c_outer, ip);
}

