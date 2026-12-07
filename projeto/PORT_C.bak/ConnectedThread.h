/* j2c v4: ConnectedThread (de BluetoothController.java) */
#ifndef J2C_CONNECTEDTHREAD_H
#define J2C_CONNECTEDTHREAD_H

typedef struct ConnectedThread {
    int32_t __cls;
    BluetoothController *j2c_outer;
    BluetoothConnect * bluetoothConnect;
    InputStream * inputStream;
    BluetoothConnectionListener * listener;
    OutputStream * outputStream;
    BluetoothSocket * socket;
    const char * tag;
} ConnectedThread;


void ConnectedThread___init(ConnectedThread *self, BluetoothSocket * bluetoothSocket, BluetoothConnect * bluetoothConnect2, BluetoothConnectionListener * bluetoothConnectionListener, const char * str);
ConnectedThread *ConnectedThread_new(BluetoothController *j2c_outer, BluetoothSocket * bluetoothSocket, BluetoothConnect * bluetoothConnect2, BluetoothConnectionListener * bluetoothConnectionListener, const char * str);
void ConnectedThread_run(ConnectedThread *self);
void ConnectedThread_write(ConnectedThread *self, int8_t * bArr);
void ConnectedThread_cancel(ConnectedThread *self);
#endif
