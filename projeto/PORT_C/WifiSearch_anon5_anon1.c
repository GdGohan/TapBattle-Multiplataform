/* j2c v4: WifiSearch_anon5_anon1 */
#include "j2c_all.h"

void WifiSearch_anon5_anon1___init(WifiSearch_anon5_anon1 *self) {
    if (!self) return;
}

WifiSearch_anon5_anon1 *WifiSearch_anon5_anon1_new(WifiSearch_anon5 *j2c_outer, J2CList * j2c_cap_devices, const char * j2c_cap_subnet) {
    WifiSearch_anon5_anon1 *self = (WifiSearch_anon5_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(WifiSearch_anon5_anon1));
    if (!self) return NULL;
    self->__cls = WifiSearch_anon5_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    self->devices = j2c_cap_devices;
    self->subnet = J2C_strkeep(j2c_cap_subnet);
    WifiSearch_anon5_anon1___init(self);
    return self;
}

/* parcial: 3 TODO */
void WifiSearch_anon5_anon1_run(WifiSearch_anon5_anon1 *self) {
    for (int32_t i = 1; (i <= 254); (i++)) {
        {
        const char * ip = J2C_concat(J2C_concat(self->subnet, "."), Str_valueOfI((int32_t)(i)));
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        InetAddress * addr = InetAddress_getByName(ip);
        if (((!j2c_virt_equals_1((void *)(addr), J2C_TODO("campo desconhecido", "myip"))) && J2C_TODO("API externa sem esse metodo", "InetAddress.isReachable"))) {
            {
            J2CList_add(self->devices, (void *)(J2C_strkeep(ip)));
            }
        }
        }
    }
    J2C_TODO("metodo desconhecido", "runOnUiThread");
}

