/* j2c v4: WifiSearch */
#include "j2c_all.h"

static void wifi_finish(WifiSearch *self, int32_t code);

extern AndroidGLView *g_net_view;
/* setResult(codigo) + finish(): fecha a tela e entrega o resultado ao jogo (touhouflowerstap.onActivityResult, requestCode 1). */



static void wifi_finish(WifiSearch *self, int32_t code);

extern AndroidGLView *g_net_view;
/* setResult(codigo) + finish(): fecha a tela e entrega o resultado ao jogo (touhouflowerstap.onActivityResult, requestCode 1). */



static void wifi_finish(WifiSearch *self, int32_t code);

extern AndroidGLView *g_net_view;
/* setResult(codigo) + finish(): fecha a tela e entrega o resultado ao jogo (touhouflowerstap.onActivityResult, requestCode 1). */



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

bool WifiSearch_isNetworkAvailable(WifiSearch *self) {
    (void)self;
    return true;       /* sem ConnectivityManager: se nao houver rede, getLocalIpAddress avisa (e conexoes por IP manual ainda funcionam em loopback/LAN) */
}

bool WifiSearch_dispatchKeyEvent(WifiSearch *self, KeyEvent * keyEvent) {
    if (((KeyEvent_getAction(keyEvent) != WifiSearch_REQUEST_ENABLE_NETWORK) || (KeyEvent_getKeyCode(keyEvent) != 4))) { return false; }
    if ((!self->bSearchEnd)) { WifiSearch_killBluetooth__1(self, 255); }
    return true;
}

extern AndroidGLView *g_net_view;
/* setResult(codigo) + finish(): fecha a tela e entrega o resultado ao jogo (touhouflowerstap.onActivityResult, requestCode 1). */
static void wifi_finish(WifiSearch *self, int32_t code) {
    if (self->bSearchEnd && !self->cancelBtn) return;
    (self->bSearchEnd = true);
    WifiSearch_releaseNetwork(self);
    if (self->loadingDialog != NULL && Dialog_isShowing(self->loadingDialog)) { Dialog_dismiss(self->loadingDialog); }
    UiOverlay_setBackHandler(NULL, NULL);
    UiRoot_dismissAll(UiOverlay_root());                         /* escolhas (servidor/cliente, IP) ainda abertas */
    UiRoot_setContentView(UiOverlay_root(), NULL);
    (self->cancelBtn = NULL); (self->retryBtn = NULL);
    GlobalWork *gw = (g_net_view != NULL) ? g_net_view->gw : NULL;
    if (gw == NULL) { return; }
    (gw->bRenderStop = false);
    if (code == (-1)) {
        (gw->iBluetoothOK = 1);
        j2c_virt_start_0((void *)(ConnectionManajer_getInstance()));
    } else {
        (gw->iBluetoothOK = (-1));
        j2c_virt_dispose_0((void *)(ConnectionManajer_getInstance()));
        ConnectionManajer_clearInstance();
    }
    (gw->bluetoothIntent = NULL);
}
/* setResult(codigo) + finish(): fecha a tela e entrega o resultado ao jogo (touhouflowerstap.onActivityResult, requestCode 1). */
void WifiSearch_killBluetooth__0(WifiSearch *self) { wifi_finish(self, 255); }

void WifiSearch_killBluetooth__1(WifiSearch *self, int32_t i) { wifi_finish(self, i); }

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

/* completo: 0 TODO */
void WifiSearch_onClick(WifiSearch *self, View * view) {
    if ((View_getId(view) == WifiSearch_cancelInt)) {
        {
        WifiSearch_killBluetooth__0(self);
        }
    } else if ((View_getId(view) == WifiSearch_retryInt)) {
        {
        WifiSearch_releaseNetwork(self);
        WifiSearch_checkBluetooth(self);
        }
    }
}

static void wifi_btn_click(View *v, void *u) { WifiSearch_onClick((WifiSearch *)u, v); }
static bool wifi_back(const KeyEvent *e, void *u) {              /* BACK/MENU: igual ao onKeyDown da Activity */
    WifiSearch *self = (WifiSearch *)u;
    if (e->action == KeyEvent_ACTION_DOWN && (e->keyCode == 4 || e->keyCode == 82)) { WifiSearch_onKeyDown(self, e->keyCode, (KeyEvent *)e); return true; }
    return false;                                               /* D-pad/OK: navegacao normal da UI */
}
void WifiSearch_onCreate(WifiSearch *self, Bundle * bundle) {
    (void)bundle;
    (self->mContext = NULL);                                     /* Dialog_new(NULL)/Toast: usam a raiz de UI padrao */
    (self->bSearchEnd = false);
    View *root = LinearLayout_new(LinearLayout_VERTICAL);
    View_setPadding(root, 16, 14, 16, 14); View_setBackgroundColor(root, 0xFF14203Cu);
    View *title = TextView_new("Wi-Fi multiplayer"); TextView_setTextSize(title, 20); TextView_setTextColor(title, Color_WHITE);
    ViewGroup_addView(root, title, NULL);
    View *row = LinearLayout_new(LinearLayout_HORIZONTAL);
    (WifiSearch_cancelInt = 2131099649); (WifiSearch_retryInt = 2131099650);
    (self->cancelBtn = (Button *)Button_new("Cancel")); View_setId(self->cancelBtn, WifiSearch_cancelInt);
    (self->retryBtn = (Button *)Button_new("Retry")); View_setId(self->retryBtn, WifiSearch_retryInt);
    View_setOnClickListener(self->cancelBtn, wifi_btn_click, self);
    View_setOnClickListener(self->retryBtn, wifi_btn_click, self);
    ViewGroup_addView(row, self->cancelBtn, NULL); ViewGroup_addView(row, self->retryBtn, NULL);
    LayoutParams rl = LayoutParams_make(LP_WRAP_CONTENT, LP_WRAP_CONTENT); LayoutParams_setMargins(&rl, 0, 10, 0, 0);
    ViewGroup_addView(root, row, &rl);
    UiRoot_setContentView(UiOverlay_root(), root);
    UiOverlay_setBackHandler(wifi_back, self);
    WifiSearch_checkBluetooth(self);
}

void WifiSearch_onDestroy(WifiSearch *self) {
    if ((!self->bSearchEnd)) { WifiSearch_releaseNetwork(self); }
}

bool WifiSearch_onKeyDown(WifiSearch *self, int32_t i, KeyEvent * keyEvent) {
    (void)keyEvent;
    if (((i != 4) && (i != 82))) { return false; }
    if ((!self->bSearchEnd)) { WifiSearch_killBluetooth__1(self, 255); }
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

void WifiSearch_getLocalIpAddress(WifiSearch *self, OnIPSelectedListener * listener) {
    char ip[64] = "";
    InetAddress * addr = NULL;
    if (ap_net_local_ip(ip, sizeof ip)) {
        addr = InetAddress_getByName(ip);
        if (!WifiSearch_isPrivateIP(self, addr)) { addr = NULL; }     /* so redes locais (10.x, 172.x, 192.168.x), como no original */
    }
    if (addr == NULL) {
        Toast_show(Toast_makeText(NULL, "No local network found. Connect to Wi-Fi/LAN.", 1));
        WifiSearch_killBluetooth__0(self);
        return;
    }
    (self->myip = addr);
    j2c_virt_onIPSelected_1((void *)(listener), addr);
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

void WifiSearch_scanNetworkDevices(WifiSearch *self) {
    /* "Automatic" no Android varre a sub-rede com InetAddress.isReachable (ICMP). Aqui vai direto para o IP manual, que funciona em todas as plataformas. */
    WifiSearch_showIpInputDialog(self);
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

/* completo: 0 TODO */
void WifiSearch_setServer(WifiSearch *self) {
    WifiSearch_loadingD(self);
    AlertDialogBuilder * builder = AlertDialogBuilder_new(NULL);
    AlertDialogBuilder_setTitle(builder, "Enter Server IP");
    const char * * kbHints = J2C_NEWARR(const char *, 2);
    (kbHints[0] = J2C_strkeep(((WifiSearch_ServerOnline == NULL) ? "IP / host" : WifiSearch_ServerOnline)));
    (kbHints[1] = J2C_strkeep(Str_valueOfI(WifiSearch_portInt)));
    bool * kbNum = J2C_NEWARR(bool, 2);
    (kbNum[1] = true);
    OnScreenKeyboard * kb = OnScreenKeyboard_new(self, kbHints, NULL, kbNum);
    AlertDialogBuilder_setView(builder, OnScreenKeyboard_view(kb));
    AlertDialogBuilder_setPositiveButton(builder, "OK", (DialogClickCb)j2c_tramp_DialogClickCb_onClick_2, (void *)(WifiSearch_anon10_new(self, kb)));
    AlertDialogBuilder_setNegativeButton(builder, "Cancel", (DialogClickCb)j2c_tramp_DialogClickCb_onClick_2, (void *)(WifiSearch_anon11_new(self)));
    AlertDialogBuilder_setCancelable(builder, false);
    AlertDialogBuilder_show(builder);
}

void WifiSearch_showToast(WifiSearch *self, const char * str) {
    (void)self;
    Toast_show(Toast_makeText(NULL, str, 0));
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
    const char * * kbHints = J2C_NEWARR(const char *, 1);
    (kbHints[0] = "IP");
    OnScreenKeyboard * kb = OnScreenKeyboard_new(self, kbHints, NULL, NULL);
    AlertDialogBuilder_setView(builder, OnScreenKeyboard_view(kb));
    AlertDialogBuilder_setPositiveButton(builder, "OK", (DialogClickCb)j2c_tramp_DialogClickCb_onClick_2, (void *)(WifiSearch_anon16_new(self, kb)));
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

