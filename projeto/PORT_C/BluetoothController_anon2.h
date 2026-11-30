/* j2c v4: BluetoothController_anon2 (de BluetoothController.java) */
#ifndef J2C_BLUETOOTHCONTROLLER_ANON2_H
#define J2C_BLUETOOTHCONTROLLER_ANON2_H

typedef struct BluetoothController_anon2 {
    int32_t __cls;
    BluetoothController *j2c_outer;
    BluetoothConnectionListener * bluetoothConnectionListener;
    const char * str;
} BluetoothController_anon2;


void BluetoothController_anon2___init(BluetoothController_anon2 *self);
BluetoothController_anon2 *BluetoothController_anon2_new(BluetoothController *j2c_outer, BluetoothConnectionListener * j2c_cap_bluetoothConnectionListener, const char * j2c_cap_str);
void BluetoothController_anon2_run(BluetoothController_anon2 *self);
#endif
