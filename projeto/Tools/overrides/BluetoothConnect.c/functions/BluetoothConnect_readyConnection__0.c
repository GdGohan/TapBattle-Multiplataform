void BluetoothConnect_readyConnection__0(BluetoothConnect *self, BluetoothConnectionListener * bluetoothConnectionListener, const char * str) {
    if (Str_eq(BluetoothController_getState(BluetoothController_getInstance()), BluetoothController_STATE_NONE)) {
        {
        BluetoothController_start(BluetoothController_getInstance(), self, bluetoothConnectionListener, str, J2C_TODO("metodo de objeto sem tipo", "fromString"), self->bluetoothAdapter);
        }
    }
}
