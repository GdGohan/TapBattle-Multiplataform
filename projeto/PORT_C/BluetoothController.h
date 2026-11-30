/* j2c v4: BluetoothController (de BluetoothController.java) */
#ifndef J2C_BLUETOOTHCONTROLLER_H
#define J2C_BLUETOOTHCONTROLLER_H

typedef struct BluetoothController {
    int32_t __cls;
    AcceptThread * acceptThread;
    ConnectThread * connectThread;
    ConnectedThread * connectedThread;
    const char * state;
} BluetoothController;

extern const char * BluetoothController_STATE_CONNECTED;
extern const char * BluetoothController_STATE_CONNECTING;
extern const char * BluetoothController_STATE_LISTEN;
extern const char * BluetoothController_STATE_NONE;
extern BluetoothController * BluetoothController_instance;

void BluetoothController___init(BluetoothController *self);
BluetoothController *BluetoothController_new(void);
BluetoothController * BluetoothController_getInstance(void);
void BluetoothController_start(BluetoothController *self, BluetoothConnect * bluetoothConnect, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, UUID * uuid, BluetoothAdapter * bluetoothAdapter);
void BluetoothController_connect(BluetoothController *self, BluetoothDevice * bluetoothDevice, BluetoothConnect * bluetoothConnect, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, UUID * uuid, BluetoothAdapter * bluetoothAdapter);
void BluetoothController_connected(BluetoothController *self, BluetoothSocket * bluetoothSocket, BluetoothDevice * bluetoothDevice, BluetoothConnect * bluetoothConnect, BluetoothConnectionListener * bluetoothConnectionListener, const char * str);
void BluetoothController_stop(BluetoothController *self, BluetoothConnect * bluetoothConnect, BluetoothConnectionListener * bluetoothConnectionListener, const char * str);
void BluetoothController_write(BluetoothController *self, int8_t * bArr);
void BluetoothController_connectionFailed(BluetoothController *self, BluetoothConnect * bluetoothConnect, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, const char * str2);
void BluetoothController_connectionLost(BluetoothController *self, BluetoothConnect * bluetoothConnect, BluetoothConnectionListener * bluetoothConnectionListener, const char * str);
const char * BluetoothController_getState(BluetoothController *self);
void BluetoothController__clinit(void);
#endif
