/* j2c v4: BluetoothClientThread */
#include "j2c_all.h"

void BluetoothClientThread___init(BluetoothClientThread *self, Context * context, BluetoothDevice * bluetoothDevice, BluetoothAdapter * bluetoothAdapter) {
    if (!self) return;
    (self->mContext = context);
    BluetoothSocket * bluetoothSocket = NULL;
    (self->mDevice = bluetoothDevice);
    (self->myClientAdapter = bluetoothAdapter);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (bluetoothSocket = J2C_TODO("metodo de objeto externo", "BluetoothDevice.createRfcommSocketToServiceRecord"));
    (self->clientSocket = bluetoothSocket);
    ProgressDialog * unused = (self->j2c_outer->loadingDialog = Dialog_new(self->mContext));
    J2C_TODO("API externa sem esse metodo", "ProgressDialog.setProgressStyle");
    J2C_TODO("API externa sem esse metodo", "ProgressDialog.setTitle");
    ProgressDialog_setMessage(self->j2c_outer->loadingDialog, J2C_TODO("metodo inexistente", "BluetoothSearch.getString"));
    Dialog_show(self->j2c_outer->loadingDialog);
}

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

/* parcial: 4 TODO */
const char * BluetoothClientThread_doInBackground(BluetoothClientThread *self, Void * voidArr) {
    if (J2C_TODO("metodo de objeto externo", "BluetoothAdapter.isDiscovering")) {
        {
        J2C_TODO("metodo de objeto externo", "BluetoothAdapter.cancelDiscovery");
        }
    }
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
            J2C_TODO("metodo de objeto externo", "BluetoothSocket.connect");
            j2c_virt_setSocket_2_BluetoothSocket_boolean((void *)(ConnectionManajer_getInstance()), self->clientSocket, false);
            const char * j2c_return_2 = "ok";
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                IOException * iOException = e;
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                j2c_virt_close_0((void *)(self->clientSocket));
                return "err";
            }
        }
    }
}

/* parcial: 1 TODO */
void BluetoothClientThread_onCancelled(BluetoothClientThread *self) {
    J2C_TODO("super sem base traduzida");
    Dialog_dismiss(self->j2c_outer->loadingDialog);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if ((self->clientSocket != NULL)) {
        {
        j2c_virt_close_0((void *)(self->clientSocket));
        }
    }
    bool unused = (self->j2c_outer->bClientwaiot = false);
    BluetoothSearch_ServerStart(self->j2c_outer, self->mContext, self->j2c_outer->BtAdapter);
}

/* parcial: 1 TODO */
void BluetoothClientThread_onPostExecute(BluetoothClientThread *self, const char * str) {
    J2C_TODO("super sem base traduzida");
    Dialog_dismiss(self->j2c_outer->loadingDialog);
    if (Str_eq(str, "ok")) {
        {
        BluetoothSearch_killBluetooth__1(self->j2c_outer, (-1));
        }
    } else if (Str_eq(str, "cancel")) {
        {
        BluetoothSearch_killBluetooth__1(self->j2c_outer, (-1));
        }
    } else {
        {
        bool unused = (self->j2c_outer->bClientwaiot = false);
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        if ((self->clientSocket != NULL)) {
            {
            j2c_virt_close_0((void *)(self->clientSocket));
            }
        }
        bool unused2 = (self->j2c_outer->bClientwaiot = false);
        BluetoothSearch_ServerStart(self->j2c_outer, self->mContext, self->j2c_outer->BtAdapter);
        }
    }
}

/* parcial: 1 TODO */
void BluetoothClientThread_onPreExecute(BluetoothClientThread *self) {
    J2C_TODO("super sem base traduzida");
}

