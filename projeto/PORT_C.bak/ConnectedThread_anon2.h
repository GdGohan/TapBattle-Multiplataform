/* j2c v4: ConnectedThread_anon2 (de BluetoothController.java) */
#ifndef J2C_CONNECTEDTHREAD_ANON2_H
#define J2C_CONNECTEDTHREAD_ANON2_H

typedef struct ConnectedThread_anon2 {
    int32_t __cls;
    ConnectedThread *j2c_outer;
    int8_t * bArr;
} ConnectedThread_anon2;


void ConnectedThread_anon2___init(ConnectedThread_anon2 *self);
ConnectedThread_anon2 *ConnectedThread_anon2_new(ConnectedThread *j2c_outer, int8_t * j2c_cap_bArr);
void ConnectedThread_anon2_run(ConnectedThread_anon2 *self);
#endif
