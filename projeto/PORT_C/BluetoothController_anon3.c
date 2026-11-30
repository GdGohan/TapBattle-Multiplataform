/* j2c v4: BluetoothController_anon3 */
#include "j2c_all.h"

void BluetoothController_anon3___init(BluetoothController_anon3 *self) {
    if (!self) return;
}

BluetoothController_anon3 *BluetoothController_anon3_new(BluetoothController *j2c_outer, BluetoothConnectionListener * j2c_cap_bluetoothConnectionListener, const char * j2c_cap_str, const char * j2c_cap_str2) {
    BluetoothController_anon3 *self = (BluetoothController_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(BluetoothController_anon3));
    if (!self) return NULL;
    self->__cls = BluetoothController_anon3_CLSID;
    self->j2c_outer = j2c_outer;
    self->bluetoothConnectionListener = j2c_cap_bluetoothConnectionListener;
    self->str = J2C_strkeep(j2c_cap_str);
    self->str2 = J2C_strkeep(j2c_cap_str2);
    BluetoothController_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void BluetoothController_anon3_run(BluetoothController_anon3 *self) {
    j2c_virt_onConnectionError_3((void *)(self->bluetoothConnectionListener), self->str, self->j2c_outer->state, self->str2);
}

