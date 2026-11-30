/* j2c v4: MainActivity_anon1 */
#include "j2c_all.h"

void MainActivity_anon1___init(MainActivity_anon1 *self) {
    if (!self) return;
}

MainActivity_anon1 *MainActivity_anon1_new(MainActivity *j2c_outer) {
    MainActivity_anon1 *self = (MainActivity_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(MainActivity_anon1));
    if (!self) return NULL;
    self->__cls = MainActivity_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    MainActivity_anon1___init(self);
    return self;
}

/* parcial: 3 TODO */
void MainActivity_anon1_onCheckedChanged(MainActivity_anon1 *self, CompoundButton * compoundButton, bool z) {
    if (z) {
        {
        BluetoothConnect_activateBluetooth(self->j2c_outer->Bluetooth);
        BluetoothConnect_readyConnection__0(self->j2c_outer->Bluetooth, self->j2c_outer->_Bluetooth_bluetooth_connection_listener, "Bluetooth");
        MainActivity__Get_paired_devices(self->j2c_outer);
        return;
        }
    }
    J2C_TODO("metodo de objeto sem tipo", "disable");
    BluetoothConnect_readyConnection__0(self->j2c_outer->Bluetooth, self->j2c_outer->_Bluetooth_bluetooth_connection_listener, "Bluetooth");
}

