/* j2c v4: ConnectThread (de BluetoothController.java) */
#ifndef J2C_CONNECTTHREAD_H
#define J2C_CONNECTTHREAD_H

typedef struct ConnectThread {
    int32_t __cls;
    BluetoothController *j2c_outer;
    BluetoothAdapter * bluetoothAdapter;
    BluetoothConnect * bluetoothConnect;
    BluetoothDevice * device;
    BluetoothConnectionListener * listener;
    BluetoothSocket * socket;
    const char * tag;
} ConnectThread;


void ConnectThread___init(ConnectThread *self, BluetoothDevice * bluetoothDevice, BluetoothConnect * bluetoothConnect2, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, UUID * uuid, BluetoothAdapter * bluetoothAdapter2);
ConnectThread *ConnectThread_new(BluetoothController *j2c_outer, BluetoothDevice * bluetoothDevice, BluetoothConnect * bluetoothConnect2, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, UUID * uuid, BluetoothAdapter * bluetoothAdapter2);
void ConnectThread_run(ConnectThread *self);
void ConnectThread_cancel(ConnectThread *self);
#endif
