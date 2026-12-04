/* j2c v4: BluetoothServerThread */
#include "j2c_all.h"

void BluetoothServerThread___init(BluetoothServerThread *self, Context * context, BluetoothAdapter * bluetoothAdapter) {
    if (!self) return;
    (self->mContext = context);
    BluetoothServerSocket * bluetoothServerSocket = NULL;
    (self->myServerAdapter = bluetoothAdapter);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (bluetoothServerSocket = J2C_TODO("metodo de objeto externo", "BluetoothAdapter.listenUsingRfcommWithServiceRecord"));
    (self->servSock = bluetoothServerSocket);
}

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

/* completo: 0 TODO */
void BluetoothServerThread_clear(BluetoothServerThread *self) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    j2c_virt_close_0((void *)(self->servSock));
}

/* parcial: 2 TODO */
const char * BluetoothServerThread_doInBackground(BluetoothServerThread *self, Void * voidArr) {
    const char * str = "ok";
    if (J2C_TODO("metodo desconhecido", "isCancelled")) {
        {
        return "cancel";
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            j2c_virt_setSocket_2_BluetoothSocket_boolean((void *)(ConnectionManajer_getInstance()), J2C_TODO("metodo de objeto externo", "BluetoothServerSocket.accept"), true);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                IOException * iOException = e;
                (str = "");
            }
        }
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    j2c_virt_close_0((void *)(self->servSock));
    return str;
}

/* parcial: 1 TODO */
void BluetoothServerThread_onCancelled(BluetoothServerThread *self) {
    J2C_TODO("super sem base traduzida");
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    j2c_virt_close_0((void *)(self->servSock));
}

/* parcial: 1 TODO */
void BluetoothServerThread_onPostExecute(BluetoothServerThread *self, const char * str) {
    J2C_TODO("super sem base traduzida");
    if (Str_eq(str, "ok")) {
        {
        BluetoothSearch_killBluetooth__1(self->j2c_outer, (-1));
        }
    } else if (Str_eq(str, "cancel")) {
        {
        BluetoothSearch_killBluetooth__0(self->j2c_outer);
        }
    }
}

/* parcial: 1 TODO */
void BluetoothServerThread_onPreExecute(BluetoothServerThread *self) {
    J2C_TODO("super sem base traduzida");
}

