BluetoothServerThread *BluetoothServerThread_new(BluetoothSearch *j2c_outer, Context * context, BluetoothAdapter * bluetoothAdapter) {
    BluetoothServerThread *self = (BluetoothServerThread *)J2C_OBJECT_CALLOC(1, sizeof(BluetoothServerThread));
    if (!self) return NULL;
    self->__cls = BluetoothServerThread_CLSID;
    self->j2c_outer = j2c_outer;
    self->TECHBOOSTER_BTSAMPLE_UUID = J2C_TODO("metodo de objeto sem tipo", "fromString");
    self->bCanceled = false;
    self->bClientChange = false;
    BluetoothServerThread___init(self, context, bluetoothAdapter);
    return self;
}
