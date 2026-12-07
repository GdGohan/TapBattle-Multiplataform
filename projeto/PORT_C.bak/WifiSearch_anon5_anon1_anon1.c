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

/* completo: 0 TODO */
void WifiSearch_anon5_anon1_anon1_run(WifiSearch_anon5_anon1_anon1 *self) {
    if (((self->j2c_outer->j2c_outer->j2c_outer->loadingDialog != NULL) && Dialog_isShowing(self->j2c_outer->j2c_outer->j2c_outer->loadingDialog))) {
        {
        Dialog_dismiss(self->j2c_outer->j2c_outer->j2c_outer->loadingDialog);
        (self->j2c_outer->j2c_outer->j2c_outer->loadingDialog = NULL);
        }
    }
    WifiSearch_showDeviceList(self->j2c_outer->j2c_outer->j2c_outer, self->j2c_outer->devices);
    View_setEnabled(self->j2c_outer->j2c_outer->j2c_outer->cancelBtn, true);
    View_setEnabled(self->j2c_outer->j2c_outer->j2c_outer->retryBtn, true);
}

