void BluetoothConnect_startConnection__1(BluetoothConnect *self, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, const char * str2, const char * str3) {
    BluetoothController_connect(BluetoothController_getInstance(), J2C_TODO("metodo de objeto externo", "BluetoothAdapter.getRemoteDevice"), self, bluetoothConnectionListener, str3, J2C_TODO("metodo de objeto sem tipo", "fromString"), self->bluetoothAdapter);
}
