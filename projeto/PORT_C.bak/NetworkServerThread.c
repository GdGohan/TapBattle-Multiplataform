/* PSP TCP adapter: NetworkServerThread */
#include "j2c_all.h"
typedef struct { NetworkServerThread *s; const char *r; } NwsPost;
static void nws_pre(void *p) { NetworkServerThread_onPreExecute((NetworkServerThread *)p); }
static void nws_post(void *p) { NwsPost *x=p; NetworkServerThread_onPostExecute(x->s,x->r); free(x); }
static void nws_worker(void *p) { NetworkServerThread *s=p; Handler *h=Handler_new(Looper_getMainLooper()); Handler_post(h,nws_pre,s); const char *r=NetworkServerThread_doInBackground(s,NULL); if(!s->cancelled){ NwsPost *x=malloc(sizeof *x); if(x){ x->s=s; x->r=r; Handler_post(h,nws_post,x);} } }
void NetworkServerThread___init(NetworkServerThread *s,Context *c,int32_t p){if(!s)return;s->mContext=c;s->port=p;s->worker=NULL;s->cancelled=false;s->serverSocket=NULL;}
NetworkServerThread *NetworkServerThread_new(WifiSearch *o,Context *c,int32_t p){NetworkServerThread*s=J2C_OBJECT_CALLOC(1,sizeof*s);if(!s)return NULL;s->j2c_outer=o;NetworkServerThread___init(s,c,p);return s;}
void NetworkServerThread_execute(NetworkServerThread*s){if(!s||s->worker)return;s->worker=Thread_new(nws_worker,s);Thread_start(s->worker);}
void NetworkServerThread_cancel(NetworkServerThread*s,bool x){(void)x;if(!s)return;s->cancelled=true;if(s->serverSocket)ServerSocket_close(s->serverSocket);}
void NetworkServerThread_onPreExecute(NetworkServerThread*s){s->progressDialog=Dialog_new(s->mContext);ProgressDialog_setMessage(s->progressDialog,"Waiting for Wi-Fi client...");Dialog_show(s->progressDialog);}
const char *NetworkServerThread_doInBackground(NetworkServerThread*s,Void*x){(void)x;s->serverSocket=ServerSocket_new(s->port);if(!s->serverSocket)return "error";ServerSocket_setReceiveBufferSize(s->serverSocket,256*1024);Socket*q=ServerSocket_accept(s->serverSocket);if(!q||s->cancelled){ServerSocket_close(s->serverSocket);return "error";}ConnectionManajer_setSocket2(ConnectionManajer_getInstance(),q,true);ServerSocket_close(s->serverSocket);return "ok";}
void NetworkServerThread_onPostExecute(NetworkServerThread*s,const char*r){if(s->progressDialog)Dialog_dismiss(s->progressDialog);if(Str_eq(r,"ok")){WifiSearch_killBluetooth__1(s->j2c_outer,-1);return;}WifiSearch_killBluetooth__0(s->j2c_outer);Toast_show(Toast_makeText(s->mContext,"Nenhum cliente conectou. Tente de novo.",0));}
void NetworkServerThread_onCancelled(NetworkServerThread*s){NetworkServerThread_cancel(s,true);}
