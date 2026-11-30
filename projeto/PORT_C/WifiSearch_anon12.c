/* j2c v4: WifiSearch_anon12 */
#include "j2c_all.h"

void WifiSearch_anon12___init(WifiSearch_anon12 *self) {
    if (!self) return;
}

WifiSearch_anon12 *WifiSearch_anon12_new(WifiSearch *j2c_outer, const char * j2c_cap_str) {
    WifiSearch_anon12 *self = (WifiSearch_anon12 *)J2C_OBJECT_CALLOC(1, sizeof(WifiSearch_anon12));
    if (!self) return NULL;
    self->__cls = WifiSearch_anon12_CLSID;
    self->j2c_outer = j2c_outer;
    self->str = J2C_strkeep(j2c_cap_str);
    WifiSearch_anon12___init(self);
    return self;
}

/* completo: 0 TODO */
void WifiSearch_anon12_run(WifiSearch_anon12 *self) {
    WifiSearch_showIpOnScreen(self->j2c_outer, self->str);
}

