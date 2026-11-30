/* j2c v4: BluetoothController_anon2 */
#include "j2c_all.h"

void BluetoothController_anon2___init(BluetoothController_anon2 *self) {
    if (!self) return;
}

BluetoothController_anon2 *BluetoothController_anon2_new(BluetoothController *j2c_outer, BluetoothConnectionListener * j2c_cap_bluetoothConnectionListener, const char * j2c_cap_str) {
    BluetoothController_anon2 *self = (BluetoothController_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(BluetoothController_anon2));
    if (!self) return NULL;
    self->__cls = BluetoothController_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    self->bluetoothConnectionListener = j2c_cap_bluetoothConnectionListener;
    self->str = J2C_strkeep(j2c_cap_str);
    BluetoothController_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void BluetoothController_anon2_run(BluetoothController_anon2 *self) {
    j2c_virt_onConnectionStopped_1((void *)(self->bluetoothConnectionListener), self->str);
}

