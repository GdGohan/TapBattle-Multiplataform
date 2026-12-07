/* j2c v4: BluetoothController_anon1 (de BluetoothController.java) */
#ifndef J2C_BLUETOOTHCONTROLLER_ANON1_H
#define J2C_BLUETOOTHCONTROLLER_ANON1_H

typedef struct BluetoothController_anon1 {
    int32_t __cls;
    BluetoothController *j2c_outer;
    BluetoothConnectionListener * bluetoothConnectionListener;
    BluetoothDevice * bluetoothDevice;
    const char * str;
} BluetoothController_anon1;


void BluetoothController_anon1___init(BluetoothController_anon1 *self);
BluetoothController_anon1 *BluetoothController_anon1_new(BluetoothController *j2c_outer, BluetoothConnectionListener * j2c_cap_bluetoothConnectionListener, BluetoothDevice * j2c_cap_bluetoothDevice, const char * j2c_cap_str);
void BluetoothController_anon1_run(BluetoothController_anon1 *self);
#endif
