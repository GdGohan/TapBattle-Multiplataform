/* j2c v4: BluetoothController_anon4 */
#include "j2c_all.h"

void BluetoothController_anon4___init(BluetoothController_anon4 *self) {
    if (!self) return;
}

BluetoothController_anon4 *BluetoothController_anon4_new(BluetoothController *j2c_outer, BluetoothConnectionListener * j2c_cap_bluetoothConnectionListener, const char * j2c_cap_str) {
    BluetoothController_anon4 *self = (BluetoothController_anon4 *)J2C_OBJECT_CALLOC(1, sizeof(BluetoothController_anon4));
    if (!self) return NULL;
    self->__cls = BluetoothController_anon4_CLSID;
    self->j2c_outer = j2c_outer;
    self->bluetoothConnectionListener = j2c_cap_bluetoothConnectionListener;
    self->str = J2C_strkeep(j2c_cap_str);
    BluetoothController_anon4___init(self);
    return self;
}

/* completo: 0 TODO */
void BluetoothController_anon4_run(BluetoothController_anon4 *self) {
    j2c_virt_onConnectionError_3((void *)(self->bluetoothConnectionListener), self->str, self->j2c_outer->state, "Bluetooth connection is disconnected");
}

