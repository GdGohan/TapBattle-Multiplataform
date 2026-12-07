/* j2c v4: BluetoothServerThread (de BluetoothSearch.java) */
#ifndef J2C_BLUETOOTHSERVERTHREAD_H
#define J2C_BLUETOOTHSERVERTHREAD_H

typedef struct BluetoothServerThread {
    int32_t __cls;
    BluetoothSearch *j2c_outer;
    UUID * TECHBOOSTER_BTSAMPLE_UUID;
    bool bCanceled;
    bool bClientChange;
    Context * mContext;
    const char * myNumber;
    BluetoothAdapter * myServerAdapter;
    BluetoothServerSocket * servSock;
} BluetoothServerThread;


void BluetoothServerThread___init(BluetoothServerThread *self, Context * context, BluetoothAdapter * bluetoothAdapter);
BluetoothServerThread *BluetoothServerThread_new(BluetoothSearch *j2c_outer, Context * context, BluetoothAdapter * bluetoothAdapter);
void BluetoothServerThread_clear(BluetoothServerThread *self);
const char * BluetoothServerThread_doInBackground(BluetoothServerThread *self, Void * voidArr);
void BluetoothServerThread_onCancelled(BluetoothServerThread *self);
void BluetoothServerThread_onPostExecute(BluetoothServerThread *self, const char * str);
void BluetoothServerThread_onPreExecute(BluetoothServerThread *self);
#endif
