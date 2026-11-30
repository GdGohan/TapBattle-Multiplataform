/* j2c v4: BluetoothController_anon3 (de BluetoothController.java) */
#ifndef J2C_BLUETOOTHCONTROLLER_ANON3_H
#define J2C_BLUETOOTHCONTROLLER_ANON3_H

typedef struct BluetoothController_anon3 {
    int32_t __cls;
    BluetoothController *j2c_outer;
    BluetoothConnectionListener * bluetoothConnectionListener;
    const char * str;
    const char * str2;
} BluetoothController_anon3;


void BluetoothController_anon3___init(BluetoothController_anon3 *self);
BluetoothController_anon3 *BluetoothController_anon3_new(BluetoothController *j2c_outer, BluetoothConnectionListener * j2c_cap_bluetoothConnectionListener, const char * j2c_cap_str, const char * j2c_cap_str2);
void BluetoothController_anon3_run(BluetoothController_anon3 *self);
#endif
