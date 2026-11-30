/* j2c v4: AcceptThread */
#include "j2c_all.h"

void AcceptThread___init(AcceptThread *self, BluetoothConnect * bluetoothConnect2, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, UUID * uuid, BluetoothAdapter * bluetoothAdapter) {
    if (!self) return;
    (self->bluetoothConnect = bluetoothConnect2);
    (self->listener = bluetoothConnectionListener);
    (self->tag = J2C_strkeep(str));
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (self->serverSocket = J2C_TODO("metodo de objeto externo", "BluetoothAdapter.listenUsingRfcommWithServiceRecord"));
    (self->j2c_outer->state = J2C_strkeep(BluetoothController_STATE_LISTEN));
}

AcceptThread *AcceptThread_new(BluetoothController *j2c_outer, BluetoothConnect * bluetoothConnect2, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, UUID * uuid, BluetoothAdapter * bluetoothAdapter) {
    AcceptThread *self = (AcceptThread *)J2C_OBJECT_CALLOC(1, sizeof(AcceptThread));
    if (!self) return NULL;
    self->__cls = AcceptThread_CLSID;
    self->j2c_outer = j2c_outer;
    AcceptThread___init(self, bluetoothConnect2, bluetoothConnectionListener, str, uuid, bluetoothAdapter);
    return self;
}

/* completo: 0 TODO */
void AcceptThread_run(AcceptThread *self) {
    if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_UnsupportedOperationException, (const char *)("Method not decompiled: com.lotas.bluetoothchat.BluetoothController.AcceptThread.run():void"))))) return;   /* ninguem captura: sai como o Java (sem o crash) */
}

/* completo: 0 TODO */
void AcceptThread_cancel(AcceptThread *self) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    j2c_virt_close_0((void *)(self->serverSocket));
}

