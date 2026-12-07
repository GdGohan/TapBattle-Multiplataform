/* j2c v4: ConnectedThread */
#include "j2c_all.h"

void ConnectedThread___init(ConnectedThread *self, BluetoothSocket * bluetoothSocket, BluetoothConnect * bluetoothConnect2, BluetoothConnectionListener * bluetoothConnectionListener, const char * str) {
    if (!self) return;
    (self->bluetoothConnect = bluetoothConnect2);
    (self->listener = bluetoothConnectionListener);
    (self->tag = J2C_strkeep(str));
    (self->socket = bluetoothSocket);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (self->inputStream = J2C_TODO("metodo de objeto externo", "BluetoothSocket.getInputStream"));
    (self->outputStream = J2C_TODO("metodo de objeto externo", "BluetoothSocket.getOutputStream"));
    (self->j2c_outer->state = J2C_strkeep(BluetoothController_STATE_CONNECTED));
}

ConnectedThread *ConnectedThread_new(BluetoothController *j2c_outer, BluetoothSocket * bluetoothSocket, BluetoothConnect * bluetoothConnect2, BluetoothConnectionListener * bluetoothConnectionListener, const char * str) {
    ConnectedThread *self = (ConnectedThread *)J2C_OBJECT_CALLOC(1, sizeof(ConnectedThread));
    if (!self) return NULL;
    self->__cls = ConnectedThread_CLSID;
    self->j2c_outer = j2c_outer;
    ConnectedThread___init(self, bluetoothSocket, bluetoothConnect2, bluetoothConnectionListener, str);
    return self;
}

/* parcial: 1 TODO */
void ConnectedThread_run(ConnectedThread *self) {
    while (Str_eq(self->j2c_outer->state, BluetoothController_STATE_CONNECTED)) {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                int8_t * bArr = J2C_NEWARR(int8_t, 1024);
                int32_t read = InputStream_readArray(self->inputStream, bArr);
                J2C_TODO("metodo de objeto externo", "Activity.runOnUiThread");
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                    void * e = j2c_te1;
                    (void)e;
                    J2C_ex_printStackTrace(e);
                    BluetoothController_connectionLost(self->j2c_outer, self->bluetoothConnect, self->listener, self->tag);
                    return;
                }
            }
        }
        }
    }
}

/* parcial: 1 TODO */
void ConnectedThread_write(ConnectedThread *self, int8_t * bArr) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    OutputStream_writeArray(self->outputStream, bArr);
    J2C_TODO("metodo de objeto externo", "Activity.runOnUiThread");
}

/* completo: 0 TODO */
void ConnectedThread_cancel(ConnectedThread *self) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    j2c_virt_close_0((void *)(self->socket));
}

