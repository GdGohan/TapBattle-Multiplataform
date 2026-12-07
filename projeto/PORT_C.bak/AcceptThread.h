/* j2c v4: AcceptThread (de BluetoothController.java) */
#ifndef J2C_ACCEPTTHREAD_H
#define J2C_ACCEPTTHREAD_H

typedef struct AcceptThread {
    int32_t __cls;
    BluetoothController *j2c_outer;
    BluetoothConnect * bluetoothConnect;
    BluetoothConnectionListener * listener;
    BluetoothServerSocket * serverSocket;
    const char * tag;
} AcceptThread;


void AcceptThread___init(AcceptThread *self, BluetoothConnect * bluetoothConnect2, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, UUID * uuid, BluetoothAdapter * bluetoothAdapter);
AcceptThread *AcceptThread_new(BluetoothController *j2c_outer, BluetoothConnect * bluetoothConnect2, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, UUID * uuid, BluetoothAdapter * bluetoothAdapter);
void AcceptThread_run(AcceptThread *self);
void AcceptThread_cancel(AcceptThread *self);
#endif
