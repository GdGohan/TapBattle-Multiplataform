/* j2c v4: BluetoothController_anon4 (de BluetoothController.java) */
#ifndef J2C_BLUETOOTHCONTROLLER_ANON4_H
#define J2C_BLUETOOTHCONTROLLER_ANON4_H

typedef struct BluetoothController_anon4 {
    int32_t __cls;
    BluetoothController *j2c_outer;
    BluetoothConnectionListener * bluetoothConnectionListener;
    const char * str;
} BluetoothController_anon4;


void BluetoothController_anon4___init(BluetoothController_anon4 *self);
BluetoothController_anon4 *BluetoothController_anon4_new(BluetoothController *j2c_outer, BluetoothConnectionListener * j2c_cap_bluetoothConnectionListener, const char * j2c_cap_str);
void BluetoothController_anon4_run(BluetoothController_anon4 *self);
#endif
