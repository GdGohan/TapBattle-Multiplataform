/* j2c v4: WifiSearch_anon5 */
#include "j2c_all.h"

void WifiSearch_anon5___init(WifiSearch_anon5 *self) {
    if (!self) return;
}

WifiSearch_anon5 *WifiSearch_anon5_new(WifiSearch *j2c_outer) {
    WifiSearch_anon5 *self = (WifiSearch_anon5 *)J2C_OBJECT_CALLOC(1, sizeof(WifiSearch_anon5));
    if (!self) return NULL;
    self->__cls = WifiSearch_anon5_CLSID;
    self->j2c_outer = j2c_outer;
    WifiSearch_anon5___init(self);
    return self;
}

/* parcial: 1 TODO */
void WifiSearch_anon5_onIPSelected(WifiSearch_anon5 *self, InetAddress * inetAddress) {
    if ((inetAddress == NULL)) {
        {
        if (J2C_TODO("API externa sem esse metodo", "ProgressDialog.isShowing")) {
            j2c_virt_dismiss_0((void *)(self->j2c_outer->loadingDialog));
        }
        Toast_show(Toast_makeText(self->j2c_outer, "No IP selected", 0));
        return;
        }
    }
    (self->j2c_outer->myip = inetAddress);
    const char * subnet = Str_sub2(InetAddress_getHostAddress(self->j2c_outer->myip), 0, Str_lastIndexOfCharFrom(InetAddress_getHostAddress(self->j2c_outer->myip), '.', Str_len(InetAddress_getHostAddress(self->j2c_outer->myip)) - 1));
    J2CList * devices = J2CList_new();
    Thread * scanThread = Thread_new((Task)j2c_tramp_Task_run_0, (void *)(WifiSearch_anon5_anon1_new(self, devices, subnet)));
    Thread_start(scanThread);
}

