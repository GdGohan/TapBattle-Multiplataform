/* j2c v4: BluetoothSearch */
#include "j2c_all.h"

int32_t BluetoothSearch_REQUEST_DISCOVERABLE;
int32_t BluetoothSearch_REQUEST_ENABLE_BLUETOOTH;
int32_t BluetoothSearch_retryInt;
int32_t BluetoothSearch_cancelInt;
void BluetoothSearch___init(BluetoothSearch *self) {
    if (!self) return;
}

BluetoothSearch *BluetoothSearch_new(void) {
    BluetoothSearch *self = (BluetoothSearch *)J2C_OBJECT_CALLOC(1, sizeof(BluetoothSearch));
    if (!self) return NULL;
    self->__cls = BluetoothSearch_CLSID;
    self->DevieFoundReceiver = BluetoothSearch_anon1_new(self);
    self->bClientwaiot = false;
    self->bDeviceSearch = false;
    self->bRegisterReceiver = false;
    self->bSearchEnd = false;
    self->btOn = NULL;
    self->cancelBtn = NULL;
    self->client = NULL;
    self->discoverableOn = NULL;
    self->foundDevice = NULL;
    self->loadingDialog = NULL;
    self->mContext = NULL;
    self->objLock = J2C_TODO("new de classe externa", "Object");
    self->retryBtn = NULL;
    self->searchHandler = BluetoothSearch_anon2_new(self);
    self->server = NULL;
    BluetoothSearch___init(self);
    return self;
}

/* parcial: 1 TODO */
void BluetoothSearch_ClientStart(BluetoothSearch *self, Context * context, BluetoothDevice * bluetoothDevice, BluetoothAdapter * bluetoothAdapter) {
    (self->client = NULL);
    (self->client = BluetoothClientThread_new(self, context, bluetoothDevice, bluetoothAdapter));
    J2C_TODO("metodo inexistente", "BluetoothClientThread.execute");
}

/* parcial: 1 TODO */
void BluetoothSearch_ServerStart(BluetoothSearch *self, Context * context, BluetoothAdapter * bluetoothAdapter) {
    (self->server = NULL);
    (self->server = BluetoothServerThread_new(self, context, bluetoothAdapter));
    J2C_TODO("metodo inexistente", "BluetoothServerThread.execute");
}

/* parcial: 3 TODO */
void BluetoothSearch_checkBluetooth(BluetoothSearch *self) {
    if ((self->BtAdapter == NULL)) {
        {
        BluetoothSearch_killBluetooth__0(self);
        }
    } else if ((!J2C_TODO("metodo de objeto externo", "BluetoothAdapter.isEnabled"))) {
        {
        (self->btOn = J2C_TODO("new de classe externa", "Intent"));
        J2C_TODO("metodo desconhecido", "startActivityForResult");
        }
    } else {
        {
        BluetoothSearch_reqDiscoverable(self);
        }
    }
}

/* parcial: 3 TODO */
bool BluetoothSearch_dispatchKeyEvent(BluetoothSearch *self, KeyEvent * keyEvent) {
    if (((J2C_TODO("metodo de objeto externo", "KeyEvent.getAction") != 1) || (J2C_TODO("metodo de objeto externo", "KeyEvent.getKeyCode") != 4))) {
        {
        return J2C_TODO("super sem base traduzida");
        }
    }
    if ((!self->bSearchEnd)) {
        {
        BluetoothSearch_killBluetooth__1(self, 255);
        }
    }
    return true;
}

/* parcial: 3 TODO */
void BluetoothSearch_killBluetooth__0(BluetoothSearch *self) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (self->bSearchEnd = true);
            BluetoothSearch_releaseBluetooth(self);
            J2C_TODO("metodo desconhecido", "setResult");
            J2C_TODO("metodo desconhecido", "finish");
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
            }
        }
    }
}

/* parcial: 3 TODO */
void BluetoothSearch_killBluetooth__1(BluetoothSearch *self, int32_t i) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (self->bSearchEnd = true);
            BluetoothSearch_releaseBluetooth(self);
            J2C_TODO("metodo desconhecido", "setResult");
            J2C_TODO("metodo desconhecido", "finish");
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
            }
        }
    }
}

/* parcial: 2 TODO */
void BluetoothSearch_onRequestPermissionsResult(BluetoothSearch *self, int32_t requestCode, const char * * permissions, int32_t * grantResults) {
    J2C_TODO("super sem base traduzida");
    if ((requestCode == 101)) {
        {
        if (((J2C_ALEN(grantResults) > 0) && (grantResults[0] == PackageManager_PERMISSION_GRANTED))) {
            {
            BluetoothSearch_initUI(self);
            }
        } else {
            {
            J2C_TODO("metodo desconhecido", "finish");
            }
        }
        }
    }
}

/* completo: 0 TODO */
void BluetoothSearch_onActivityResult(BluetoothSearch *self, int32_t i, int32_t i2, Intent * intent) {
    (self->btOn = NULL);
    (self->discoverableOn = NULL);
    switch (i) {
    case 1:
        if ((i2 != (-1))) {
            {
            BluetoothSearch_killBluetooth__0(self);
            break;
            }
        } else {
            {
            BluetoothSearch_reqDiscoverable(self);
            break;
            }
        }
    case 2:
        if ((i2 != 0)) {
            {
            BluetoothSearch_searchBluetooth(self);
            break;
            }
        } else {
            {
            BluetoothSearch_killBluetooth__0(self);
            break;
            }
        }
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    J2C_UNUSED(0);
    Thread_sleep(20);
}

/* parcial: 2 TODO */
void BluetoothSearch_onClick(BluetoothSearch *self, View * view) {
    if ((J2C_TODO("API externa sem esse metodo", "View.getId") == BluetoothSearch_cancelInt)) {
        {
        BluetoothSearch_killBluetooth__0(self);
        }
    } else if ((J2C_TODO("API externa sem esse metodo", "View.getId") == BluetoothSearch_retryInt)) {
        {
        BluetoothSearch_releaseBluetooth(self);
        BluetoothSearch_releaseSoket(self);
        BluetoothSearch_checkBluetooth(self);
        }
    }
}

/* parcial: 11 TODO */
void BluetoothSearch_onCreate(BluetoothSearch *self, Bundle * bundle) {
    J2C_TODO("super sem base traduzida");
    if ((J2C_TODO("campo de objeto sem tipo", "SDK_INT") >= 31)) {
        {
        if ((J2C_TODO("metodo desconhecido", "checkSelfPermission") != PackageManager_PERMISSION_GRANTED)) {
            {
            J2C_TODO("metodo desconhecido", "requestPermissions");
            return;
            }
        }
        }
    } else {
        {
        BluetoothSearch_initUI(self);
        }
    }
}

/* parcial: 22 TODO */
void BluetoothSearch_initUI(BluetoothSearch *self) {
    int32_t volatile i = 0;
    int32_t volatile i2 = 0;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            const char * * split = J2C_TODO("metodo de objeto sem tipo", "split");
            (i = ((int32_t)(J2C_parseIntRadix((const char *)(split[0]), (int32_t)(10)))));
            (i2 = ((int32_t)(J2C_parseIntRadix((const char *)(split[1]), (int32_t)(10)))));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
            }
        }
    }
    if (((i > 2) || ((i == 2) && (i2 >= 3)))) {
        {
        J2C_TODO("metodo desconhecido", "setRequestedOrientation");
        }
    } else {
        {
        J2C_TODO("metodo desconhecido", "setRequestedOrientation");
        }
    }
    J2C_TODO("metodo de objeto sem tipo", "addFlags");
    J2C_TODO("metodo desconhecido", "requestWindowFeature");
    J2C_TODO("metodo desconhecido", "setContentView");
    (BluetoothSearch_cancelInt = J2C_TODO("metodo de objeto sem tipo", "getIdentifier"));
    (self->cancelBtn = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    View_setOnClickListener(self->cancelBtn, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(self));
    (BluetoothSearch_retryInt = J2C_TODO("metodo de objeto sem tipo", "getIdentifier"));
    (self->retryBtn = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    View_setOnClickListener(self->retryBtn, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(self));
    (self->BtAdapter = J2C_TODO("metodo de objeto sem tipo", "getDefaultAdapter"));
    (self->mContext = self);
    BluetoothSearch_checkBluetooth(self);
}

/* parcial: 3 TODO */
void BluetoothSearch_onDestroy(BluetoothSearch *self) {
    J2C_TODO("metodo de objeto sem tipo", "clearFlags");
    if ((!self->bSearchEnd)) {
        {
        BluetoothSearch_releaseBluetooth(self);
        }
    }
    J2C_TODO("super sem base traduzida");
}

/* parcial: 3 TODO */
bool BluetoothSearch_onKeyDown(BluetoothSearch *self, int32_t i, KeyEvent * keyEvent) {
    if (((i != 4) && (i != 82))) {
        {
        return J2C_TODO("super sem base traduzida");
        }
    }
    if ((!self->bSearchEnd)) {
        {
        J2C_TODO("metodo de objeto sem tipo", "clearFlags");
        BluetoothSearch_killBluetooth__1(self, 255);
        }
    }
    return true;
}

/* parcial: 1 TODO */
void BluetoothSearch_onPause(BluetoothSearch *self) {
    J2C_TODO("super sem base traduzida");
}

/* parcial: 1 TODO */
void BluetoothSearch_onResume(BluetoothSearch *self) {
    J2C_TODO("super sem base traduzida");
}

/* parcial: 3 TODO */
void BluetoothSearch_releaseBluetooth(BluetoothSearch *self) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if ((self->BtAdapter != NULL)) {
        {
        if (J2C_TODO("metodo de objeto externo", "BluetoothAdapter.isDiscovering")) {
            {
            J2C_TODO("metodo de objeto externo", "BluetoothAdapter.cancelDiscovery");
            }
        }
        if (self->bRegisterReceiver) {
            {
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            J2C_TODO("metodo desconhecido", "unregisterReceiver");
            (self->bRegisterReceiver = false);
            }
        }
        }
    }
    BluetoothSearch_releaseSoket(self);
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if ((self->nonPairedDeviceAdapter != NULL)) {
                {
                ArrayAdapter_clear(self->nonPairedDeviceAdapter);
                (self->nonPairedDeviceAdapter = NULL);
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e3 = j2c_te1;
                (void)e3;
            }
        }
    }
    if ((self->aDeviceList != NULL)) {
        {
        for (int32_t i = 0; (i < J2CList_size(self->aDeviceList)); (i++)) {
            {
            BluetoothDevice * bluetoothDevice = ((BluetoothDevice *)(J2CList_get(self->aDeviceList, i)));
            }
        }
        J2CList_clear(self->aDeviceList);
        }
    }
}

/* parcial: 2 TODO */
void BluetoothSearch_releaseSoket(BluetoothSearch *self) {
    if ((self->server != NULL)) {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                J2C_TODO("metodo inexistente", "BluetoothServerThread.cancel");
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                    void * e = j2c_te1;
                    (void)e;
                }
            }
        }
        (self->server = NULL);
        }
    }
    if ((self->client != NULL)) {
        {
        {
            J2CExFrame j2c_tf2;
            static const int32_t j2c_tc2[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
            if (setjmp(j2c_tf2.jb) == 0) {
                J2C_TODO("metodo inexistente", "BluetoothClientThread.cancel");
                J2C_ex_pop(&j2c_tf2);
            } else {
                void *j2c_te2 = j2c_tf2.exc;
                if (J2C_ex_is(j2c_te2, J2C_EX_Exception)) {
                    void * e2 = j2c_te2;
                    (void)e2;
                }
            }
        }
        (self->client = NULL);
        }
    }
}

/* parcial: 5 TODO */
void BluetoothSearch_reqDiscoverable(BluetoothSearch *self) {
    (self->discoverableOn = J2C_TODO("new de classe externa", "Intent"));
    J2C_TODO("metodo de objeto externo", "Intent.putExtra");
    J2C_TODO("metodo desconhecido", "startActivityForResult");
}

/* parcial: 22 TODO */
void BluetoothSearch_searchBluetooth(BluetoothSearch *self) {
    IntentFilter * intentFilter = J2C_TODO("new de classe externa", "IntentFilter");
    J2C_TODO("metodo de objeto externo", "IntentFilter.addAction");
    J2C_TODO("metodo de objeto externo", "IntentFilter.addAction");
    J2C_TODO("metodo de objeto externo", "IntentFilter.addAction");
    J2C_TODO("metodo de objeto externo", "IntentFilter.addAction");
    if (self->bRegisterReceiver) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        J2C_TODO("metodo desconhecido", "unregisterReceiver");
        }
    }
    J2C_TODO("metodo desconhecido", "registerReceiver");
    (self->bRegisterReceiver = true);
    if ((self->nonPairedDeviceAdapter != NULL)) {
        {
        (self->nonPairedDeviceAdapter = NULL);
        }
    }
    (self->nonPairedDeviceAdapter = ArrayAdapter_new());
    if (J2C_TODO("metodo de objeto externo", "BluetoothAdapter.isDiscovering")) {
        {
        J2C_TODO("metodo de objeto externo", "BluetoothAdapter.cancelDiscovery");
        }
    }
    if ((self->aDeviceList == NULL)) {
        {
        (self->aDeviceList = J2CList_new());
        }
    }
    J2CList_clear(self->aDeviceList);
    View_setEnabled(self->cancelBtn, false);
    View_setEnabled(self->retryBtn, false);
    (self->loadingDialog = Dialog_new(self->mContext));
    J2C_TODO("API externa sem esse metodo", "ProgressDialog.setProgressStyle");
    J2C_TODO("API externa sem esse metodo", "ProgressDialog.setTitle");
    ProgressDialog_setMessage(self->loadingDialog, J2C_TODO("metodo desconhecido", "getString"));
    Dialog_show(self->loadingDialog);
    (self->bDeviceSearch = false);
    J2C_TODO("metodo de objeto externo", "BluetoothAdapter.startDiscovery");
}

void BluetoothSearch__clinit(void) {
    BluetoothSearch_REQUEST_DISCOVERABLE = 2;
    BluetoothSearch_REQUEST_ENABLE_BLUETOOTH = 1;
    BluetoothSearch_retryInt = 2131099650;
    BluetoothSearch_cancelInt = 2131099649;
}

