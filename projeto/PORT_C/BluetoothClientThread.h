/* j2c v4: BluetoothClientThread (de BluetoothSearch.java) */
#ifndef J2C_BLUETOOTHCLIENTTHREAD_H
#define J2C_BLUETOOTHCLIENTTHREAD_H

typedef struct BluetoothClientThread {
    int32_t __cls;
    BluetoothSearch *j2c_outer;
    UUID * TECHBOOSTER_BTSAMPLE_UUID;
    bool bCanceled;
    bool bServerChange;
    BluetoothSocket * clientSocket;
    Context * mContext;
    BluetoothDevice * mDevice;
    BluetoothAdapter * myClientAdapter;
} BluetoothClientThread;


void BluetoothClientThread___init(BluetoothClientThread *self, Context * context, BluetoothDevice * bluetoothDevice, BluetoothAdapter * bluetoothAdapter);
BluetoothClientThread *BluetoothClientThread_new(BluetoothSearch *j2c_outer, Context * context, BluetoothDevice * bluetoothDevice, BluetoothAdapter * bluetoothAdapter);
const char * BluetoothClientThread_doInBackground(BluetoothClientThread *self, Void * voidArr);
void BluetoothClientThread_onCancelled(BluetoothClientThread *self);
void BluetoothClientThread_onPostExecute(BluetoothClientThread *self, const char * str);
void BluetoothClientThread_onPreExecute(BluetoothClientThread *self);
#endif
