/* j2c v4: WifiSearch_anon1 */
#include "j2c_all.h"

void WifiSearch_anon1___init(WifiSearch_anon1 *self) {
    if (!self) return;
}

WifiSearch_anon1 *WifiSearch_anon1_new(WifiSearch *j2c_outer) {
    WifiSearch_anon1 *self = (WifiSearch_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(WifiSearch_anon1));
    if (!self) return NULL;
    self->__cls = WifiSearch_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    WifiSearch_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void WifiSearch_anon1_onIPSelected(WifiSearch_anon1 *self, InetAddress * selectedIP) {
    if ((selectedIP != NULL)) {
        {
        InetAddress * localAddress = selectedIP;
        const char * ipMessage = J2C_concat("Your device IP: ", InetAddress_getHostAddress(localAddress));
        WifiSearch_showIpOnScreen(self->j2c_outer, ipMessage);
        WifiSearch_searchNetwork(self->j2c_outer);
        }
    }
}

