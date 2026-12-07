/* j2c v4: BluetoothConnect (de BluetoothConnect.java) */
#ifndef J2C_BLUETOOTHCONNECT_H
#define J2C_BLUETOOTHCONNECT_H

typedef struct BluetoothConnect {
    int32_t __cls;
    Activity * activity;
    BluetoothAdapter * bluetoothAdapter;
} BluetoothConnect;

extern const char * BluetoothConnect_DEFAULT_UUID;

void BluetoothConnect___init(BluetoothConnect *self, Activity * activity2);
BluetoothConnect *BluetoothConnect_new(Activity * activity2);
bool BluetoothConnect_isBluetoothEnabled(BluetoothConnect *self);
bool BluetoothConnect_isBluetoothActivated(BluetoothConnect *self);
void BluetoothConnect_activateBluetooth(BluetoothConnect *self);
const char * BluetoothConnect_getRandomUUID(BluetoothConnect *self);
void BluetoothConnect_getPairedDevices(BluetoothConnect *self, J2CList * arrayList);
void BluetoothConnect_readyConnection__0(BluetoothConnect *self, BluetoothConnectionListener * bluetoothConnectionListener, const char * str);
void BluetoothConnect_readyConnection__1(BluetoothConnect *self, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, const char * str2);
void BluetoothConnect_startConnection__0(BluetoothConnect *self, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, const char * str2);
void BluetoothConnect_startConnection__1(BluetoothConnect *self, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, const char * str2, const char * str3);
void BluetoothConnect_stopConnection(BluetoothConnect *self, BluetoothConnectionListener * bluetoothConnectionListener, const char * str);
void BluetoothConnect_sendData(BluetoothConnect *self, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, const char * str2);
Activity * BluetoothConnect_getActivity(BluetoothConnect *self);
void BluetoothConnect__clinit(void);
#endif
