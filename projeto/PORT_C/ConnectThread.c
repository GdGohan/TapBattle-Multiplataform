/* j2c v4: ConnectThread */
#include "j2c_all.h"

void ConnectThread___init(ConnectThread *self, BluetoothDevice * bluetoothDevice, BluetoothConnect * bluetoothConnect2, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, UUID * uuid, BluetoothAdapter * bluetoothAdapter2) {
    if (!self) return;
    (self->device = bluetoothDevice);
    (self->bluetoothConnect = bluetoothConnect2);
    (self->listener = bluetoothConnectionListener);
    (self->tag = J2C_strkeep(str));
    (self->bluetoothAdapter = bluetoothAdapter2);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (self->socket = J2C_TODO("metodo de objeto externo", "BluetoothDevice.createRfcommSocketToServiceRecord"));
    (self->j2c_outer->state = J2C_strkeep(BluetoothController_STATE_CONNECTING));
}

ConnectThread *ConnectThread_new(BluetoothController *j2c_outer, BluetoothDevice * bluetoothDevice, BluetoothConnect * bluetoothConnect2, BluetoothConnectionListener * bluetoothConnectionListener, const char * str, UUID * uuid, BluetoothAdapter * bluetoothAdapter2) {
    ConnectThread *self = (ConnectThread *)J2C_OBJECT_CALLOC(1, sizeof(ConnectThread));
    if (!self) return NULL;
    self->__cls = ConnectThread_CLSID;
    self->j2c_outer = j2c_outer;
    ConnectThread___init(self, bluetoothDevice, bluetoothConnect2, bluetoothConnectionListener, str, uuid, bluetoothAdapter2);
    return self;
}

/* parcial: 2 TODO */
void ConnectThread_run(ConnectThread *self) {
    J2C_TODO("metodo de objeto externo", "BluetoothAdapter.cancelDiscovery");
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            J2C_TODO("metodo de objeto externo", "BluetoothSocket.connect");
            (self->j2c_outer->connectThread = NULL);
            BluetoothController_connected(self->j2c_outer, self->socket, self->device, self->bluetoothConnect, self->listener, self->tag);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                j2c_virt_close_0((void *)(self->socket));
                BluetoothController_connectionFailed(self->j2c_outer, self->bluetoothConnect, self->listener, self->tag, J2C_ex_getMessage(e));
            }
        }
    }
}

/* completo: 0 TODO */
void ConnectThread_cancel(ConnectThread *self) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    j2c_virt_close_0((void *)(self->socket));
}

