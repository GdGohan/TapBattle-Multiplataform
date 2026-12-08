/* j2c v4: BluetoothConnect */
#include "j2c_all.h"

const char * BluetoothConnect_DEFAULT_UUID;
void BluetoothConnect___init(BluetoothConnect *self, Activity * activity2) {
    if (!self) return;
    (self->activity = activity2);
}

BluetoothConnect *BluetoothConnect_new(Activity * activity2) {
    BluetoothConnect *self = (BluetoothConnect *)J2C_OBJECT_CALLOC(1, sizeof(BluetoothConnect));
    if (!self) return NULL;
    self->__cls = BluetoothConnect_CLSID;
    self->bluetoothAdapter = J2C_TODO("metodo de objeto sem tipo", "getDefaultAdapter");
    BluetoothConnect___init(self, activity2);
    return self;
}

/* completo: 0 TODO */
bool BluetoothConnect_isBluetoothEnabled(BluetoothConnect *self) {
    if ((self->bluetoothAdapter != NULL)) {
        {
        return true;
        }
    }
    return false;
}

/* parcial: 1 TODO */
bool BluetoothConnect_isBluetoothActivated(BluetoothConnect *self) {
    if ((self->bluetoothAdapter == NULL)) {
        {
        return false;
        }
    }
    return J2C_TODO("metodo de objeto externo", "BluetoothAdapter.isEnabled");
}

/* parcial: 2 TODO */
void BluetoothConnect_activateBluetooth(BluetoothConnect *self) {
    J2C_TODO("metodo de objeto externo", "Activity.startActivity");
}

/* parcial: 1 TODO */
const char * BluetoothConnect_getRandomUUID(BluetoothConnect *self) {
    return Str_valueOfObj((const void *)(J2C_TODO("API externa sem stub", "UUID.randomUUID")));
}

/* parcial: 3 TODO */
void BluetoothConnect_getPairedDevices(BluetoothConnect *self, J2CList * arrayList) {
    J2CList * bondedDevices = J2C_TODO("metodo de objeto externo", "BluetoothAdapter.getBondedDevices");
    if ((J2CList_size(bondedDevices) > 0)) {
        {
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(bondedDevices); j2c_iNone++) {
            BluetoothDevice * next = (BluetoothDevice *)J2CList_get(bondedDevices, j2c_iNone);
            {
            J2CMap * hashMap = J2CMap_new();
            J2CMap_putK(hashMap, ((const void *)((void *)("name"))), (void *)((void *)(J2C_TODO("metodo de objeto externo", "BluetoothDevice.getName"))), J2C_K_PTR);
            J2CMap_putK(hashMap, ((const void *)((void *)("address"))), (void *)((void *)(J2C_TODO("metodo de objeto externo", "BluetoothDevice.getAddress"))), J2C_K_PTR);
            J2CList_add(arrayList, (void *)(hashMap));
            }
        }
        }
    }
}

/* parcial: 1 TODO */
void BluetoothConnect_readyConnection__0(BluetoothConnect *self, BluetoothConnectionListener * bluetoothConnectionListener, const char * str) {
    if (Str_eq(BluetoothController_getState(BluetoothController_getInstance()), BluetoothController_STATE_NONE)) {
        {
        BluetoothController_start(BluetoothController_getInstance(), self, bluetoothConnectionListener, str, J2C_TODO("metodo de objeto sem tipo", "fromString"), self->bluetoothAdapter);
        }
    }
}

/* parcial: 1 TODO */
void BluetoothConnect_readyConnection__1(BluetoothConnect *self, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, const char * str2) {
    if (Str_eq(BluetoothController_getState(BluetoothController_getInstance()), BluetoothController_STATE_NONE)) {
        {
        BluetoothController_start(BluetoothController_getInstance(), self, bluetoothConnectionListener, str2, J2C_TODO("metodo de objeto sem tipo", "fromString"), self->bluetoothAdapter);
        }
    }
}

/* parcial: 2 TODO */
void BluetoothConnect_startConnection__0(BluetoothConnect *self, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, const char * str2) {
    BluetoothController_connect(BluetoothController_getInstance(), J2C_TODO("metodo de objeto externo", "BluetoothAdapter.getRemoteDevice"), self, bluetoothConnectionListener, str2, J2C_TODO("metodo de objeto sem tipo", "fromString"), self->bluetoothAdapter);
}

/* parcial: 2 TODO */
void BluetoothConnect_startConnection__1(BluetoothConnect *self, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, const char * str2, const char * str3) {
    BluetoothController_connect(BluetoothController_getInstance(), J2C_TODO("metodo de objeto externo", "BluetoothAdapter.getRemoteDevice"), self, bluetoothConnectionListener, str3, J2C_TODO("metodo de objeto sem tipo", "fromString"), self->bluetoothAdapter);
}

/* completo: 0 TODO */
void BluetoothConnect_stopConnection(BluetoothConnect *self, BluetoothConnectionListener * bluetoothConnectionListener, const char * str) {
    BluetoothController_stop(BluetoothController_getInstance(), self, bluetoothConnectionListener, str);
}

/* completo: 0 TODO */
void BluetoothConnect_sendData(BluetoothConnect *self, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, const char * str2) {
    const char * state = BluetoothController_getState(BluetoothController_getInstance());
    if ((!Str_eq(state, BluetoothController_STATE_CONNECTED))) {
        {
        j2c_virt_onConnectionError_3((void *)(bluetoothConnectionListener), str2, state, "Bluetooth is not connected yet");
        }
    } else {
        {
        BluetoothController_write(BluetoothController_getInstance(), Str_getBytes(str));
        }
    }
}

/* completo: 0 TODO */
Activity * BluetoothConnect_getActivity(BluetoothConnect *self) {
    return self->activity;
}

void BluetoothConnect__clinit(void) {
    BluetoothConnect_DEFAULT_UUID = "00001101-0000-1000-8000-00805F9B34FB";
}

