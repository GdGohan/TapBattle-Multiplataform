/* j2c v4: BluetoothSearch (de BluetoothSearch.java) */
#ifndef J2C_BLUETOOTHSEARCH_H
#define J2C_BLUETOOTHSEARCH_H

typedef struct BluetoothSearch {
    int32_t __cls;
    BluetoothAdapter * BtAdapter;
    BroadcastReceiver * DevieFoundReceiver;
    J2CList * aDeviceList;
    AlertDialogBuilder * ab;
    bool bClientwaiot;
    bool bDeviceSearch;
    bool bRegisterReceiver;
    bool bSearchEnd;
    Intent * btOn;
    Button * cancelBtn;
    BluetoothClientThread * client;
    Intent * discoverableOn;
    BluetoothDevice * foundDevice;
    ProgressDialog * loadingDialog;
    Context * mContext;
    ArrayAdapter * nonPairedDeviceAdapter;
    void * objLock;
    Button * retryBtn;
    Handler * searchHandler;
    BluetoothServerThread * server;
} BluetoothSearch;

extern int32_t BluetoothSearch_REQUEST_DISCOVERABLE;
extern int32_t BluetoothSearch_REQUEST_ENABLE_BLUETOOTH;
extern int32_t BluetoothSearch_retryInt;
extern int32_t BluetoothSearch_cancelInt;

void BluetoothSearch___init(BluetoothSearch *self);
BluetoothSearch *BluetoothSearch_new(void);
void BluetoothSearch_ClientStart(BluetoothSearch *self, Context * context, BluetoothDevice * bluetoothDevice, BluetoothAdapter * bluetoothAdapter);
void BluetoothSearch_ServerStart(BluetoothSearch *self, Context * context, BluetoothAdapter * bluetoothAdapter);
void BluetoothSearch_checkBluetooth(BluetoothSearch *self);
bool BluetoothSearch_dispatchKeyEvent(BluetoothSearch *self, KeyEvent * keyEvent);
void BluetoothSearch_killBluetooth__0(BluetoothSearch *self);
void BluetoothSearch_killBluetooth__1(BluetoothSearch *self, int32_t i);
void BluetoothSearch_onRequestPermissionsResult(BluetoothSearch *self, int32_t requestCode, const char * * permissions, int32_t * grantResults);
void BluetoothSearch_onActivityResult(BluetoothSearch *self, int32_t i, int32_t i2, Intent * intent);
void BluetoothSearch_onClick(BluetoothSearch *self, View * view);
void BluetoothSearch_onCreate(BluetoothSearch *self, Bundle * bundle);
void BluetoothSearch_initUI(BluetoothSearch *self);
void BluetoothSearch_onDestroy(BluetoothSearch *self);
bool BluetoothSearch_onKeyDown(BluetoothSearch *self, int32_t i, KeyEvent * keyEvent);
void BluetoothSearch_onPause(BluetoothSearch *self);
void BluetoothSearch_onResume(BluetoothSearch *self);
void BluetoothSearch_releaseBluetooth(BluetoothSearch *self);
void BluetoothSearch_releaseSoket(BluetoothSearch *self);
void BluetoothSearch_reqDiscoverable(BluetoothSearch *self);
void BluetoothSearch_searchBluetooth(BluetoothSearch *self);
void BluetoothSearch__clinit(void);
#endif
