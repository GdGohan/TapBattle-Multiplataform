/* j2c v4: WifiSearch_anon5_anon1_anon1 */
#include "j2c_all.h"

void WifiSearch_anon5_anon1_anon1___init(WifiSearch_anon5_anon1_anon1 *self) {
    if (!self) return;
}

WifiSearch_anon5_anon1_anon1 *WifiSearch_anon5_anon1_anon1_new(WifiSearch_anon5_anon1 *j2c_outer) {
    WifiSearch_anon5_anon1_anon1 *self = (WifiSearch_anon5_anon1_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(WifiSearch_anon5_anon1_anon1));
    if (!self) return NULL;
    self->__cls = WifiSearch_anon5_anon1_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    WifiSearch_anon5_anon1_anon1___init(self);
    return self;
}

/* parcial: 10 TODO */
void WifiSearch_anon5_anon1_anon1_run(WifiSearch_anon5_anon1_anon1 *self) {
    if (((J2C_TODO("campo desconhecido", "loadingDialog") != NULL) && J2C_TODO("metodo de objeto sem tipo", "isShowing"))) {
        {
        J2C_TODO("metodo de objeto sem tipo", "dismiss");
        (J2C_TODO("campo desconhecido", "loadingDialog") = NULL);
        }
    }
    WifiSearch_showDeviceList(self->j2c_outer->j2c_outer->j2c_outer, self->j2c_outer->devices);
    J2C_TODO("metodo de objeto sem tipo", "setEnabled");
    J2C_TODO("metodo de objeto sem tipo", "setEnabled");
}

