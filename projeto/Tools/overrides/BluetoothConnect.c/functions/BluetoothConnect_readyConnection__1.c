void BluetoothConnect_readyConnection__1(BluetoothConnect *self, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, const char * str2) {
    if (Str_eq(BluetoothController_getState(BluetoothController_getInstance()), BluetoothController_STATE_NONE)) {
        {
        BluetoothController_start(BluetoothController_getInstance(), self, bluetoothConnectionListener, str2, J2C_TODO("metodo de objeto sem tipo", "fromString"), self->bluetoothAdapter);
        }
    }
}
