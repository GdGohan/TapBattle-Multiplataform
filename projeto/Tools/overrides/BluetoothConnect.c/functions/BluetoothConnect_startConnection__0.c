void BluetoothConnect_startConnection__0(BluetoothConnect *self, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, const char * str2) {
    BluetoothController_connect(BluetoothController_getInstance(), J2C_TODO("metodo de objeto externo", "BluetoothAdapter.getRemoteDevice"), self, bluetoothConnectionListener, str2, J2C_TODO("metodo de objeto sem tipo", "fromString"), self->bluetoothAdapter);
}
