#!/usr/bin/env python3
"""Adapta o ciclo AsyncTask Java para workers PSP depois do j2c."""
from pathlib import Path
import re

import sys

ROOT = Path(__file__).resolve().parents[1]
# Uso: patch_psp_network.py [dir_gerado]   (padrao: PORT_C)
OUT = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "PORT_C"


def _rd(p):
    return p.read_text(encoding='utf-8')


def _wr(p, t):
    p.write_text(t, encoding='utf-8', newline='\n')

CLIENT_C = r'''/* PSP TCP adapter: NetworkClientThread */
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
'''
SERVER_C = r'''/* PSP TCP adapter: NetworkServerThread */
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
'''

def add_fields(name, fields, decls):
    p=OUT/f"{name}.h"; t=_rd(p)
    marker='} '+name+';'
    if 'Thread *worker;' not in t: t=t.replace(marker, fields+'\n'+marker)
    for d in decls:
        if d not in t: t=t.replace(f'{name} *{name}_new', d+'\n'+f'{name} *{name}_new')
    _wr(p, t)

_wr(OUT/'NetworkClientThread.c', CLIENT_C)
_wr(OUT/'NetworkServerThread.c', SERVER_C)
add_fields('NetworkClientThread','    Thread *worker;\n    bool cancelled;', ['void NetworkClientThread_execute(NetworkClientThread *self);','void NetworkClientThread_cancel(NetworkClientThread *self, bool mayInterrupt);'])
add_fields('NetworkServerThread','    Thread *worker;\n    bool cancelled;', ['void NetworkServerThread_execute(NetworkServerThread *self);','void NetworkServerThread_cancel(NetworkServerThread *self, bool mayInterrupt);'])

p=OUT/'WifiSearch.c'; t=_rd(p)
t=t.replace('J2C_TODO("metodo inexistente", "NetworkClientThread.execute")','NetworkClientThread_execute(self->client)')
t=t.replace('J2C_TODO("metodo inexistente", "NetworkServerThread.execute")','NetworkServerThread_execute(self->server)')
t=t.replace('J2C_TODO("metodo inexistente", "NetworkServerThread.cancel")','NetworkServerThread_cancel(self->server, true)')
t=t.replace('J2C_TODO("metodo inexistente", "NetworkClientThread.cancel")','NetworkClientThread_cancel(self->client, true)')
t=t.replace('InetAddress * ipAddress = J2C_TODO("metodo de objeto sem tipo", "getByName")','InetAddress * ipAddress = InetAddress_getByName(ip)')
_wr(p, t)

p=OUT/'ConnectionManajer.h'; t=_rd(p)
if 'worker;' not in t:t=t.replace('} ConnectionManajer;','    Thread *worker;\n} ConnectionManajer;')
_wr(p, t)

p=OUT/'ConnectionManajer.c'; t=_rd(p)
if 'static void cm_worker(void *p);' not in t:      # o override de setSocket2 pode vir antes da definicao
    t=t.replace('#include "j2c_all.h"\n', '#include "j2c_all.h"\nstatic void cm_worker(void *p);\n', 1)
if 'static void cm_worker(void *p) {' not in t:
    t=t.replace('ConnectionManajer * ConnectionManajer_instance;','ConnectionManajer * ConnectionManajer_instance;\nstatic void cm_worker(void *p) { ConnectionManajer_run((ConnectionManajer *)p); }')
if 'self->worker = NULL;' not in t:
    t=t.replace('self->btSocket2 = NULL;','self->btSocket2 = NULL;\n    self->worker = NULL;',1)
pattern = r'(void ConnectionManajer_setSocket2\([\s\S]*?\n)(    J2C_TODO\("try/catch não traduzido", "Throwable"\);\n})'
t, n = re.subn(pattern, r'\1    self->bConnect = self->in != NULL && self->out != NULL;\n    if (self->worker == NULL) { self->worker = Thread_new(cm_worker, self); Thread_start(self->worker); }\n}', t, count=1)
_wr(p, t)
print('adaptação PSP TCP aplicada')
