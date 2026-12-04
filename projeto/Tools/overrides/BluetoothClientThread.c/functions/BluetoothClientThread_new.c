BluetoothClientThread *BluetoothClientThread_new(BluetoothSearch *j2c_outer, Context * context, BluetoothDevice * bluetoothDevice, BluetoothAdapter * bluetoothAdapter) {
    BluetoothClientThread *self = (BluetoothClientThread *)J2C_OBJECT_CALLOC(1, sizeof(BluetoothClientThread));
    if (!self) return NULL;
    self->__cls = BluetoothClientThread_CLSID;
    self->j2c_outer = j2c_outer;
    self->TECHBOOSTER_BTSAMPLE_UUID = J2C_TODO("metodo de objeto sem tipo", "fromString");
    self->bCanceled = false;
    self->bServerChange = false;
    BluetoothClientThread___init(self, context, bluetoothDevice, bluetoothAdapter);
    return self;
}
