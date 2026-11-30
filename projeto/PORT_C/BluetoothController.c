/* j2c v4: BluetoothController */
#include "j2c_all.h"

const char * BluetoothController_STATE_CONNECTED;
const char * BluetoothController_STATE_CONNECTING;
const char * BluetoothController_STATE_LISTEN;
const char * BluetoothController_STATE_NONE;
BluetoothController * BluetoothController_instance;
void BluetoothController___init(BluetoothController *self) {
    if (!self) return;
}

BluetoothController *BluetoothController_new(void) {
    BluetoothController *self = (BluetoothController *)J2C_OBJECT_CALLOC(1, sizeof(BluetoothController));
    if (!self) return NULL;
    self->__cls = BluetoothController_CLSID;
    self->state = J2C_strkeep(BluetoothController_STATE_NONE);
    BluetoothController___init(self);
    return self;
}

/* completo: 0 TODO */
BluetoothController * BluetoothController_getInstance(void) {
    BluetoothController * bluetoothController;
    if ((BluetoothController_instance == NULL)) {
        {
        (BluetoothController_instance = BluetoothController_new());
        }
    }
    (bluetoothController = BluetoothController_instance);
    return bluetoothController;
}

/* completo: 0 TODO */
void BluetoothController_start(BluetoothController *self, BluetoothConnect * bluetoothConnect, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, UUID * uuid, BluetoothAdapter * bluetoothAdapter) {
    if ((self->connectThread != NULL)) {
        {
        ConnectThread_cancel(self->connectThread);
        (self->connectThread = NULL);
        }
    }
    if ((self->connectedThread != NULL)) {
        {
        ConnectedThread_cancel(self->connectedThread);
        (self->connectedThread = NULL);
        }
    }
    if ((self->acceptThread != NULL)) {
        {
        AcceptThread_cancel(self->acceptThread);
        (self->acceptThread = NULL);
        }
    }
    (self->acceptThread = AcceptThread_new(self, bluetoothConnect, bluetoothConnectionListener, str, uuid, bluetoothAdapter));
    j2c_virt_start_0((void *)(self->acceptThread));
}

/* completo: 0 TODO */
void BluetoothController_connect(BluetoothController *self, BluetoothDevice * bluetoothDevice, BluetoothConnect * bluetoothConnect, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, UUID * uuid, BluetoothAdapter * bluetoothAdapter) {
    if ((Str_eq(self->state, BluetoothController_STATE_CONNECTING) && (self->connectThread != NULL))) {
        {
        ConnectThread_cancel(self->connectThread);
        (self->connectThread = NULL);
        }
    }
    if ((self->connectedThread != NULL)) {
        {
        ConnectedThread_cancel(self->connectedThread);
        (self->connectedThread = NULL);
        }
    }
    (self->connectThread = ConnectThread_new(self, bluetoothDevice, bluetoothConnect, bluetoothConnectionListener, str, uuid, bluetoothAdapter));
    j2c_virt_start_0((void *)(self->connectThread));
}

/* parcial: 1 TODO */
void BluetoothController_connected(BluetoothController *self, BluetoothSocket * bluetoothSocket, BluetoothDevice * bluetoothDevice, BluetoothConnect * bluetoothConnect, BluetoothConnectionListener * bluetoothConnectionListener, const char * str) {
    if ((self->connectThread != NULL)) {
        {
        ConnectThread_cancel(self->connectThread);
        (self->connectThread = NULL);
        }
    }
    if ((self->connectedThread != NULL)) {
        {
        ConnectedThread_cancel(self->connectedThread);
        (self->connectedThread = NULL);
        }
    }
    if ((self->acceptThread != NULL)) {
        {
        AcceptThread_cancel(self->acceptThread);
        (self->acceptThread = NULL);
        }
    }
    (self->connectedThread = ConnectedThread_new(self, bluetoothSocket, bluetoothConnect, bluetoothConnectionListener, str));
    j2c_virt_start_0((void *)(self->connectedThread));
    J2C_TODO("metodo de objeto externo", "Activity.runOnUiThread");
}

/* parcial: 1 TODO */
void BluetoothController_stop(BluetoothController *self, BluetoothConnect * bluetoothConnect, BluetoothConnectionListener * bluetoothConnectionListener, const char * str) {
    if ((self->connectThread != NULL)) {
        {
        ConnectThread_cancel(self->connectThread);
        (self->connectThread = NULL);
        }
    }
    if ((self->connectedThread != NULL)) {
        {
        ConnectedThread_cancel(self->connectedThread);
        (self->connectedThread = NULL);
        }
    }
    if ((self->acceptThread != NULL)) {
        {
        AcceptThread_cancel(self->acceptThread);
        (self->acceptThread = NULL);
        }
    }
    (self->state = J2C_strkeep(BluetoothController_STATE_NONE));
    J2C_TODO("metodo de objeto externo", "Activity.runOnUiThread");
}

/* completo: 0 TODO */
void BluetoothController_write(BluetoothController *self, int8_t * bArr) {
    if (Str_eq(self->state, BluetoothController_STATE_CONNECTED)) {
        {
        ConnectedThread * connectedThread2 = self->connectedThread;
        ConnectedThread_write(connectedThread2, bArr);
        }
    }
}

/* parcial: 1 TODO */
void BluetoothController_connectionFailed(BluetoothController *self, BluetoothConnect * bluetoothConnect, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, const char * str2) {
    (self->state = J2C_strkeep(BluetoothController_STATE_NONE));
    J2C_TODO("metodo de objeto externo", "Activity.runOnUiThread");
}

/* parcial: 1 TODO */
void BluetoothController_connectionLost(BluetoothController *self, BluetoothConnect * bluetoothConnect, BluetoothConnectionListener * bluetoothConnectionListener, const char * str) {
    (self->state = J2C_strkeep(BluetoothController_STATE_NONE));
    J2C_TODO("metodo de objeto externo", "Activity.runOnUiThread");
}

/* completo: 0 TODO */
const char * BluetoothController_getState(BluetoothController *self) {
    return self->state;
}

void BluetoothController__clinit(void) {
    BluetoothController_STATE_CONNECTED = "connected";
    BluetoothController_STATE_CONNECTING = "connecting";
    BluetoothController_STATE_LISTEN = "listen";
    BluetoothController_STATE_NONE = "none";
}

