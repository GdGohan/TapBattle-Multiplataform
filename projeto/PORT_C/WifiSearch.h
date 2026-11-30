/* j2c v4: WifiSearch (de WifiSearch.java) */
#ifndef J2C_WIFISEARCH_H
#define J2C_WIFISEARCH_H

typedef struct WifiSearch {
    int32_t __cls;
    J2CList * aDeviceList;
    AlertDialogBuilder * ab;
    ArrayAdapter * nonPairedDeviceAdapter;
    void * objLock;
    bool bRegisterReceiver;
    Context * mContext;
    Button * cancelBtn;
    Button * retryBtn;
    ProgressDialog * loadingDialog;
    NetworkServerThread * server;
    NetworkClientThread * client;
    bool bClientwait;
    bool bDeviceSearch;
    bool bSearchEnd;
    InetAddress * foundDevice;
    InetAddress * myip;
    int32_t port;
} WifiSearch;

extern int32_t WifiSearch_REQUEST_DISCOVERABLE;
extern int32_t WifiSearch_REQUEST_ENABLE_NETWORK;
extern const char * WifiSearch_ServerOnline;
extern int32_t WifiSearch_portInt;
extern int32_t WifiSearch_cancelInt;
extern int32_t WifiSearch_retryInt;

void WifiSearch___init(WifiSearch *self);
WifiSearch *WifiSearch_new(void);
void WifiSearch_ClientStart(WifiSearch *self, Context * context, InetAddress * ipAddress, int32_t port);
void WifiSearch_ServerStart(WifiSearch *self, Context * context, int32_t port);
void WifiSearch_checkBluetooth(WifiSearch *self);
bool WifiSearch_isNetworkAvailable(WifiSearch *self);
bool WifiSearch_dispatchKeyEvent(WifiSearch *self, KeyEvent * keyEvent);
void WifiSearch_killBluetooth__0(WifiSearch *self);
void WifiSearch_killBluetooth__1(WifiSearch *self, int32_t i);
void WifiSearch_onActivityResult(WifiSearch *self, int32_t i, int32_t i2, Intent * intent);
void WifiSearch_onClick(WifiSearch *self, View * view);
void WifiSearch_onCreate(WifiSearch *self, Bundle * bundle);
void WifiSearch_onDestroy(WifiSearch *self);
bool WifiSearch_onKeyDown(WifiSearch *self, int32_t i, KeyEvent * keyEvent);
void WifiSearch_releaseNetwork(WifiSearch *self);
void WifiSearch_releaseSocket(WifiSearch *self);
void WifiSearch_reqDiscoverable2(WifiSearch *self);
bool WifiSearch_isPrivateIP(WifiSearch *self, InetAddress * inetAddress);
void WifiSearch_getLocalIpAddress(WifiSearch *self, OnIPSelectedListener * listener);
void WifiSearch_showDeviceList(WifiSearch *self, J2CList * devices);
void WifiSearch_scanNetworkDevices(WifiSearch *self);
void WifiSearch_reqDiscoverable(WifiSearch *self);
void WifiSearch_searchNetwork(WifiSearch *self);
void WifiSearch_setServer(WifiSearch *self);
void WifiSearch_showToast(WifiSearch *self, const char * str);
void WifiSearch_loadingD(WifiSearch *self);
void WifiSearch_server(WifiSearch *self);
void WifiSearch_showIpInputDialog(WifiSearch *self);
void WifiSearch_showIpOnScreen(WifiSearch *self, const char * ipMessage);
void WifiSearch_connectToDevice(WifiSearch *self, const char * ip);
void WifiSearch__clinit(void);
#endif
