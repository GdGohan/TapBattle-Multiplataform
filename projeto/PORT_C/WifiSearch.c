/* j2c v4: WifiSearch */
#include "j2c_all.h"

int32_t WifiSearch_REQUEST_DISCOVERABLE;
int32_t WifiSearch_REQUEST_ENABLE_NETWORK;
const char * WifiSearch_ServerOnline;
int32_t WifiSearch_portInt;
int32_t WifiSearch_cancelInt;
int32_t WifiSearch_retryInt;
void WifiSearch___init(WifiSearch *self) {
    if (!self) return;
}

WifiSearch *WifiSearch_new(void) {
    WifiSearch *self = (WifiSearch *)J2C_OBJECT_CALLOC(1, sizeof(WifiSearch));
    if (!self) return NULL;
    self->__cls = WifiSearch_CLSID;
    self->objLock = J2C_TODO("new de classe externa", "Object");
    self->bRegisterReceiver = false;
    self->mContext = NULL;
    self->cancelBtn = NULL;
    self->retryBtn = NULL;
    self->loadingDialog = NULL;
    self->server = NULL;
    self->client = NULL;
    self->bClientwait = false;
    self->bDeviceSearch = false;
    self->bSearchEnd = false;
    self->foundDevice = NULL;
    self->port = 5000;
    WifiSearch___init(self);
    return self;
}

void WifiSearch_ClientStart(WifiSearch *self, Context * context, InetAddress * ipAddress, int32_t port) {
    (self->client = NULL);
    (self->client = NetworkClientThread_new(self, context, ipAddress, port));
    NetworkClientThread_execute(self->client);
}

void WifiSearch_ServerStart(WifiSearch *self, Context * context, int32_t port) {
    (self->server = NULL);
    (self->server = NetworkServerThread_new(self, context, port));
    NetworkServerThread_execute(self->server);
}

/* completo: 0 TODO */
void WifiSearch_checkBluetooth(WifiSearch *self) {
    if ((!WifiSearch_isNetworkAvailable(self))) {
        {
        WifiSearch_killBluetooth__0(self);
        }
    } else {
        {
        WifiSearch_reqDiscoverable(self);
        }
    }
}

/* parcial: 2 TODO */
bool WifiSearch_isNetworkAvailable(WifiSearch *self) {
    ConnectivityManager * cm = ((ConnectivityManager *)(J2C_TODO("metodo desconhecido", "getSystemService")));
    NetworkInfo * activeNetwork = ConnectivityManager_getActiveNetworkInfo(cm);
    return ((activeNetwork != NULL) && NetworkInfo_isConnectedOrConnecting(activeNetwork));
}

/* parcial: 3 TODO */
bool WifiSearch_dispatchKeyEvent(WifiSearch *self, KeyEvent * keyEvent) {
    if (((J2C_TODO("metodo de objeto externo", "KeyEvent.getAction") != WifiSearch_REQUEST_ENABLE_NETWORK) || (J2C_TODO("metodo de objeto externo", "KeyEvent.getKeyCode") != 4))) {
        {
        return J2C_TODO("super sem base traduzida");
        }
    }
    if ((!self->bSearchEnd)) {
        {
        WifiSearch_killBluetooth__1(self, 255);
        }
    }
    return true;
}

/* parcial: 3 TODO */
void WifiSearch_killBluetooth__0(WifiSearch *self) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (self->bSearchEnd = true);
            WifiSearch_releaseNetwork(self);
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
void WifiSearch_killBluetooth__1(WifiSearch *self, int32_t i) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (self->bSearchEnd = true);
            WifiSearch_releaseNetwork(self);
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

/* completo: 0 TODO */
void WifiSearch_onActivityResult(WifiSearch *self, int32_t i, int32_t i2, Intent * intent) {
    switch (i) {
    case 1:
        if ((i2 != (-1))) {
            {
            WifiSearch_killBluetooth__0(self);
            break;
            }
        } else {
            {
            j2c_virt_dispose_0((void *)(ConnectionManajer_getInstance()));
            ConnectionManajer_clearInstance();
            WifiSearch_reqDiscoverable(self);
            break;
            }
        }
    case 2:
        WifiSearch_searchNetwork(self);
        break;
    }
}

/* parcial: 2 TODO */
void WifiSearch_onClick(WifiSearch *self, View * view) {
    if ((J2C_TODO("API externa sem esse metodo", "View.getId") == WifiSearch_cancelInt)) {
        {
        WifiSearch_killBluetooth__0(self);
        }
    } else if ((J2C_TODO("API externa sem esse metodo", "View.getId") == WifiSearch_retryInt)) {
        {
        WifiSearch_releaseNetwork(self);
        WifiSearch_checkBluetooth(self);
        }
    }
}

/* parcial: 21 TODO */
void WifiSearch_onCreate(WifiSearch *self, Bundle * bundle) {
    J2C_TODO("super sem base traduzida");
    int32_t volatile i = 0;
    int32_t volatile i2 = 0;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            const char * * split = J2C_TODO("metodo de objeto sem tipo", "split");
            (i = ((int32_t)(J2C_parseIntRadix((const char *)(split[0]), (int32_t)(10)))));
            (i2 = ((int32_t)(J2C_parseIntRadix((const char *)(split[WifiSearch_REQUEST_ENABLE_NETWORK]), (int32_t)(10)))));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
            }
        }
    }
    if (((i > WifiSearch_REQUEST_DISCOVERABLE) || ((i == WifiSearch_REQUEST_DISCOVERABLE) && (i2 >= 3)))) {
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
    (WifiSearch_cancelInt = J2C_TODO("metodo de objeto sem tipo", "getIdentifier"));
    (self->cancelBtn = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    View_setOnClickListener(self->cancelBtn, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(self));
    (WifiSearch_retryInt = J2C_TODO("metodo de objeto sem tipo", "getIdentifier"));
    (self->retryBtn = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    View_setOnClickListener(self->retryBtn, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(self));
    (self->mContext = self);
    WifiSearch_checkBluetooth(self);
}

/* parcial: 3 TODO */
void WifiSearch_onDestroy(WifiSearch *self) {
    J2C_TODO("metodo de objeto sem tipo", "clearFlags");
    if ((!self->bSearchEnd)) {
        {
        WifiSearch_releaseNetwork(self);
        }
    }
    J2C_TODO("super sem base traduzida");
}

/* parcial: 3 TODO */
bool WifiSearch_onKeyDown(WifiSearch *self, int32_t i, KeyEvent * keyEvent) {
    if (((i != 4) && (i != 82))) {
        {
        return J2C_TODO("super sem base traduzida");
        }
    }
    if ((!self->bSearchEnd)) {
        {
        J2C_TODO("metodo de objeto sem tipo", "clearFlags");
        WifiSearch_killBluetooth__1(self, 255);
        }
    }
    return true;
}

/* completo: 0 TODO */
void WifiSearch_releaseNetwork(WifiSearch *self) {
    WifiSearch_releaseSocket(self);
    if ((self->nonPairedDeviceAdapter != NULL)) {
        {
        ArrayAdapter_clear(self->nonPairedDeviceAdapter);
        (self->nonPairedDeviceAdapter = NULL);
        }
    }
    if ((self->aDeviceList != NULL)) {
        {
        J2CList_clear(self->aDeviceList);
        }
    }
}

void WifiSearch_releaseSocket(WifiSearch *self) {
    if ((self->server != NULL)) {
        {
        /* J2C_REVIEW: try/catch aproximado */
        NetworkServerThread_cancel(self->server, true);
        J2C_TODO("try/catch não traduzido", "Throwable");
        (self->server = NULL);
        }
    }
    if ((self->client != NULL)) {
        {
        /* J2C_REVIEW: try/catch aproximado */
        NetworkClientThread_cancel(self->client, true);
        J2C_TODO("try/catch não traduzido", "Throwable");
        (self->client = NULL);
        }
    }
}

/* completo: 0 TODO */
void WifiSearch_reqDiscoverable2(WifiSearch *self) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            WifiSearch_getLocalIpAddress(self, WifiSearch_anon1_new(self));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
            }
        }
    }
}

/* completo: 0 TODO */
bool WifiSearch_isPrivateIP(WifiSearch *self, InetAddress * inetAddress) {
    const char * ip = InetAddress_getHostAddress(inetAddress);
    return ((Str_startsWith(ip, "10.") || Str_startsWith(ip, "172.")) || Str_startsWith(ip, "192.168"));
}

/* parcial: 12 TODO */
void WifiSearch_getLocalIpAddress(WifiSearch *self, OnIPSelectedListener * listener) {
    J2CList * validIPs = J2CList_new();
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    for (Enumeration * en = J2C_TODO("metodo de objeto sem tipo", "getNetworkInterfaces"); J2C_TODO("metodo de objeto externo", "Enumeration.hasMoreElements"); ) {
        {
        NetworkInterface * intf = J2C_TODO("metodo de objeto externo", "Enumeration.nextElement");
        for (Enumeration * enumIpAddr = J2C_TODO("metodo de objeto externo", "NetworkInterface.getInetAddresses"); J2C_TODO("metodo de objeto externo", "Enumeration.hasMoreElements"); ) {
            {
            InetAddress * inetAddress = J2C_TODO("metodo de objeto externo", "Enumeration.nextElement");
            if (WifiSearch_isPrivateIP(self, inetAddress)) {
                {
                J2CList_add(validIPs, (void *)(inetAddress));
                }
            }
            }
        }
        }
    }
    if ((J2CList_size(validIPs) == 0)) {
        {
        j2c_virt_onIPSelected_1((void *)(listener), NULL);
        return;
        }
    }
    J2CList * ipStrings = J2CList_new();
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(validIPs); j2c_iNone++) {
        InetAddress * addr = (InetAddress *)J2CList_get(validIPs, j2c_iNone);
        {
        J2CList_add(ipStrings, (void *)(J2C_strkeep(InetAddress_getHostAddress(addr))));
        }
    }
    ArrayAdapter * adapter = ArrayAdapter_new();
    J2C_TODO("metodo de objeto sem tipo", "show");
}

/* parcial: 3 TODO */
void WifiSearch_showDeviceList(WifiSearch *self, J2CList * devices) {
    if ((J2CList_size(devices) == 0)) {
        {
        Toast_show(Toast_makeText(self, "No devices found", 0));
        View_setEnabled(self->cancelBtn, true);
        View_setEnabled(self->retryBtn, true);
        return;
        }
    }
    AlertDialogBuilder * builder = AlertDialogBuilder_new(NULL);
    AlertDialogBuilder_setTitle(builder, "Select a device");
    ArrayAdapter * adapter = ArrayAdapter_new();
    J2C_TODO("metodo de objeto externo", "AlertDialog.Builder.setAdapter");
    AlertDialogBuilder_setNegativeButton(builder, "Cancel", NULL, NULL);
    AlertDialogBuilder_setCancelable(builder, false);
    AlertDialogBuilder_show(builder);
}

/* parcial: 3 TODO */
void WifiSearch_scanNetworkDevices(WifiSearch *self) {
    if ((self->loadingDialog == NULL)) {
        {
        (self->loadingDialog = Dialog_new(self->mContext));
        J2C_TODO("API externa sem esse metodo", "ProgressDialog.setProgressStyle");
        J2C_TODO("API externa sem esse metodo", "ProgressDialog.setTitle");
        ProgressDialog_setMessage(self->loadingDialog, "Please wait...");
        Dialog_setCancelable(self->loadingDialog, false);
        }
    }
    Dialog_show(self->loadingDialog);
    WifiSearch_getLocalIpAddress(self, WifiSearch_anon5_new(self));
}

/* completo: 0 TODO */
void WifiSearch_reqDiscoverable(WifiSearch *self) {
    AlertDialogBuilder * builder = AlertDialogBuilder_new(NULL);
    AlertDialogBuilder_setTitle(builder, "Select Role");
    AlertDialogBuilder_setPositiveButton(builder, "LAN", (DialogClickCb)j2c_tramp_DialogClickCb_onClick_2, (void *)(WifiSearch_anon6_new(self)));
    AlertDialogBuilder_setNeutralButton(builder, "Online", (DialogClickCb)j2c_tramp_DialogClickCb_onClick_2, (void *)(WifiSearch_anon7_new(self)));
    AlertDialogBuilder_setCancelable(builder, false);
    AlertDialogBuilder_show(builder);
}

/* completo: 0 TODO */
void WifiSearch_searchNetwork(WifiSearch *self) {
    AlertDialogBuilder * builder = AlertDialogBuilder_new(NULL);
    AlertDialogBuilder_setTitle(builder, "Select Role");
    AlertDialogBuilder_setPositiveButton(builder, "Server (Player 1)", (DialogClickCb)j2c_tramp_DialogClickCb_onClick_2, (void *)(WifiSearch_anon8_new(self)));
    AlertDialogBuilder_setNegativeButton(builder, "Client (Player 2)", (DialogClickCb)j2c_tramp_DialogClickCb_onClick_2, (void *)(WifiSearch_anon9_new(self)));
    AlertDialogBuilder_setCancelable(builder, false);
    AlertDialogBuilder_show(builder);
    (self->bDeviceSearch = true);
}

/* parcial: 2 TODO */
void WifiSearch_setServer(WifiSearch *self) {
    WifiSearch_loadingD(self);
    AlertDialogBuilder * builder = AlertDialogBuilder_new(NULL);
    AlertDialogBuilder_setTitle(builder, "Enter Server IP");
    LinearLayout * layout = LinearLayout_new(self);
    LinearLayout_setOrientation(layout, 1);
    EditText * input = EditText_new();
    EditText_setHint(input, WifiSearch_ServerOnline);
    EditText * inputNumero = EditText_new();
    EditText_setHint(inputNumero, J2C_TODO("metodo de objeto sem tipo", "valueOf"));
    EditText_setInputType(inputNumero, InputType_TYPE_CLASS_NUMBER);
    ViewGroup_addView(layout, input, NULL);
    ViewGroup_addView(layout, inputNumero, NULL);
    AlertDialogBuilder_setView(builder, layout);
    AlertDialogBuilder_setPositiveButton(builder, "OK", (DialogClickCb)j2c_tramp_DialogClickCb_onClick_2, (void *)(WifiSearch_anon10_new(self, input, inputNumero)));
    AlertDialogBuilder_setNegativeButton(builder, "Cancel", (DialogClickCb)j2c_tramp_DialogClickCb_onClick_2, (void *)(WifiSearch_anon11_new(self)));
    AlertDialogBuilder_setCancelable(builder, false);
    AlertDialogBuilder_show(builder);
}

/* parcial: 1 TODO */
void WifiSearch_showToast(WifiSearch *self, const char * str) {
    J2C_TODO("metodo desconhecido", "runOnUiThread");
}

/* parcial: 4 TODO */
void WifiSearch_loadingD(WifiSearch *self) {
    View_setEnabled(self->cancelBtn, false);
    View_setEnabled(self->retryBtn, false);
    (self->loadingDialog = Dialog_new(self->mContext));
    J2C_TODO("API externa sem esse metodo", "ProgressDialog.setProgressStyle");
    J2C_TODO("API externa sem esse metodo", "ProgressDialog.setTitle");
    ProgressDialog_setMessage(self->loadingDialog, "Please wait...");
    Dialog_setCancelable(self->loadingDialog, true);
    J2C_TODO("API externa sem esse metodo", "ProgressDialog.setOnCancelListener");
}

/* completo: 0 TODO */
void WifiSearch_server(WifiSearch *self) {
    WifiSearch_loadingD(self);
    AlertDialogBuilder * builder = AlertDialogBuilder_new(NULL);
    AlertDialogBuilder_setTitle(builder, "Automatic or Manual");
    AlertDialogBuilder_setPositiveButton(builder, "Automatic", (DialogClickCb)j2c_tramp_DialogClickCb_onClick_2, (void *)(WifiSearch_anon14_new(self)));
    AlertDialogBuilder_setNegativeButton(builder, "Manual", (DialogClickCb)j2c_tramp_DialogClickCb_onClick_2, (void *)(WifiSearch_anon15_new(self)));
    AlertDialogBuilder_setCancelable(builder, false);
    AlertDialogBuilder_show(builder);
    (self->bDeviceSearch = true);
}

/* completo: 0 TODO */
void WifiSearch_showIpInputDialog(WifiSearch *self) {
    AlertDialogBuilder * builder = AlertDialogBuilder_new(NULL);
    AlertDialogBuilder_setTitle(builder, "Enter Device IP");
    EditText * input = EditText_new();
    AlertDialogBuilder_setView(builder, input);
    AlertDialogBuilder_setPositiveButton(builder, "OK", (DialogClickCb)j2c_tramp_DialogClickCb_onClick_2, (void *)(WifiSearch_anon16_new(self, input)));
    AlertDialogBuilder_setNegativeButton(builder, "Cancel", (DialogClickCb)j2c_tramp_DialogClickCb_onClick_2, (void *)(WifiSearch_anon17_new(self)));
    AlertDialogBuilder_setCancelable(builder, false);
    AlertDialogBuilder_show(builder);
}

/* completo: 0 TODO */
void WifiSearch_showIpOnScreen(WifiSearch *self, const char * ipMessage) {
    Toast_show(Toast_makeText(self, ipMessage, 1));
}

/* completo: 0 TODO */
void WifiSearch_connectToDevice(WifiSearch *self, const char * ip) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    InetAddress * ipAddress = InetAddress_getByName(ip);
    WifiSearch_ClientStart(self, self->mContext, ipAddress, self->port);
}

void WifiSearch__clinit(void) {
    WifiSearch_REQUEST_DISCOVERABLE = 2;
    WifiSearch_REQUEST_ENABLE_NETWORK = 1;
    WifiSearch_ServerOnline = "server.dbtapz.com.br";
    WifiSearch_portInt = 5000;
    WifiSearch_cancelInt = 2131099649;
    WifiSearch_retryInt = 2131099650;
}

