/* PSP TCP adapter: NetworkClientThread */
#include "j2c_all.h"
/* AsyncTask: onPre/onPostExecute rodam na thread principal (a UI do Android nao e thread-safe); doInBackground na thread de trabalho. */
typedef struct { NetworkClientThread *s; const char *r; } NwcPost;
static void nwc_pre(void *p) { NetworkClientThread_onPreExecute((NetworkClientThread *)p); }
static void nwc_post(void *p) { NwcPost *x=p; NetworkClientThread_onPostExecute(x->s,x->r); free(x); }
static void nwc_worker(void *p) { NetworkClientThread *s=p; Handler *h=Handler_new(Looper_getMainLooper()); Handler_post(h,nwc_pre,s); const char *r=NetworkClientThread_doInBackground(s,NULL); if(!s->cancelled){ NwcPost *x=malloc(sizeof *x); if(x){ x->s=s; x->r=r; Handler_post(h,nwc_post,x);} } }
void NetworkClientThread___init(NetworkClientThread *s, Context *c, InetAddress *a, int32_t p) { if(!s)return; s->mContext=c; s->serverAddress=a; s->port=p; s->worker=NULL; s->cancelled=false; s->socket=NULL; s->progressDialog=Dialog_new(c); ProgressDialog_setMessage(s->progressDialog,"Connecting to Wi-Fi..."); Dialog_show(s->progressDialog); }
NetworkClientThread *NetworkClientThread_new(WifiSearch *o, Context *c, InetAddress *a, int32_t p) { NetworkClientThread *s=J2C_OBJECT_CALLOC(1,sizeof *s); if(!s)return NULL; s->j2c_outer=o; s->error=""; NetworkClientThread___init(s,c,a,p); return s; }
void NetworkClientThread_execute(NetworkClientThread *s) { if(!s||s->worker)return; s->worker=Thread_new(nwc_worker,s); Thread_start(s->worker); }
void NetworkClientThread_cancel(NetworkClientThread *s,bool x) { (void)x; if(!s)return; s->cancelled=true; s->bCanceled=true; if(s->socket)Socket_close(s->socket); }
void NetworkClientThread_onPreExecute(NetworkClientThread *s) {(void)s;}
const char *NetworkClientThread_doInBackground(NetworkClientThread *s,Void *x) { (void)x; for(int i=0;i<5&&!s->cancelled;i++){ Socket *q=Socket_new(); s->socket=q; InetSocketAddress *a=InetSocketAddress_new(s->serverAddress,s->port); if(q&&a&&Socket_connect(q,a)==0){ConnectionManajer_setSocket2(ConnectionManajer_getInstance(),q,false); s->socket=NULL; return "Wi-Fi Connected";} s->socket=NULL; if(q)Socket_close(q); if(i<4)Thread_sleep(1000); } s->error="TCP connection failed"; return "Wi-Fi Connection Failed"; }
void NetworkClientThread_onPostExecute(NetworkClientThread *s,const char *r) { if(s->progressDialog)Dialog_dismiss(s->progressDialog); if(Str_eq(r,"Wi-Fi Connected")){ WifiSearch_killBluetooth__1(s->j2c_outer,-1); return; } WifiSearch_killBluetooth__0(s->j2c_outer); NetworkClientThread_showError(s, (s->error && *s->error) ? s->error : "Nao foi possivel conectar ao servidor. Verifique o IP e a rede."); }
void NetworkClientThread_showError(NetworkClientThread *s,const char *m) { Toast_show(Toast_makeText(s->mContext,m,0)); }
bool NetworkClientThread_isWiFiConnection(NetworkClientThread *s) { return s&&s->serverAddress&&s->port!=0; }
