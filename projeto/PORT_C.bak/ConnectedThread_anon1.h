/* j2c v4: ConnectedThread_anon1 (de BluetoothController.java) */
#ifndef J2C_CONNECTEDTHREAD_ANON1_H
#define J2C_CONNECTEDTHREAD_ANON1_H

typedef struct ConnectedThread_anon1 {
    int32_t __cls;
    ConnectedThread *j2c_outer;
    int8_t * bArr;
    int32_t read;
} ConnectedThread_anon1;


void ConnectedThread_anon1___init(ConnectedThread_anon1 *self);
ConnectedThread_anon1 *ConnectedThread_anon1_new(ConnectedThread *j2c_outer, int8_t * j2c_cap_bArr, int32_t j2c_cap_read);
void ConnectedThread_anon1_run(ConnectedThread_anon1 *self);
#endif
