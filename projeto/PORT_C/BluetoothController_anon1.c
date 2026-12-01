/* j2c v4: BluetoothController_anon1 */
#include "j2c_all.h"

void BluetoothController_anon1___init(BluetoothController_anon1 *self) {
    if (!self) return;
}

BluetoothController_anon1 *BluetoothController_anon1_new(BluetoothController *j2c_outer, BluetoothConnectionListener * j2c_cap_bluetoothConnectionListener, BluetoothDevice * j2c_cap_bluetoothDevice, const char * j2c_cap_str) {
    BluetoothController_anon1 *self = (BluetoothController_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(BluetoothController_anon1));
    if (!self) return NULL;
    self->__cls = BluetoothController_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    self->bluetoothConnectionListener = j2c_cap_bluetoothConnectionListener;
    self->bluetoothDevice = j2c_cap_bluetoothDevice;
    self->str = J2C_strkeep(j2c_cap_str);
    BluetoothController_anon1___init(self);
    return self;
}

/* parcial: 2 TODO */
void BluetoothController_anon1_run(BluetoothController_anon1 *self) {
    J2CMap * hashMap = J2CMap_new();
    J2CMap_putK(hashMap, ((const void *)((void *)("name"))), (void *)((void *)(J2C_TODO("metodo de objeto externo", "BluetoothDevice.getName"))), J2C_K_PTR);
    J2CMap_putK(hashMap, ((const void *)((void *)("address"))), (void *)((void *)(J2C_TODO("metodo de objeto externo", "BluetoothDevice.getAddress"))), J2C_K_PTR);
    j2c_virt_onConnected_2((void *)(self->bluetoothConnectionListener), self->str, hashMap);
}

