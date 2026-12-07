/* j2c v4: NetworkServerThread (de WifiSearch.java) */
#ifndef J2C_NETWORKSERVERTHREAD_H
#define J2C_NETWORKSERVERTHREAD_H

typedef struct NetworkServerThread {
    int32_t __cls;
    WifiSearch *j2c_outer;
    Context * mContext;
    int32_t port;
    ServerSocket * serverSocket;
    DataOutputStream * out;
    DataInputStream * in;
    ProgressDialog * progressDialog;
    Thread *worker;
    bool cancelled;
} NetworkServerThread;


void NetworkServerThread___init(NetworkServerThread *self, Context * context, int32_t port);
void NetworkServerThread_execute(NetworkServerThread *self);
void NetworkServerThread_cancel(NetworkServerThread *self, bool mayInterrupt);
NetworkServerThread *NetworkServerThread_new(WifiSearch *j2c_outer, Context * context, int32_t port);
void NetworkServerThread_onPreExecute(NetworkServerThread *self);
const char * NetworkServerThread_doInBackground(NetworkServerThread *self, Void * voidArr);
void NetworkServerThread_onPostExecute(NetworkServerThread *self, const char * result);
void NetworkServerThread_onCancelled(NetworkServerThread *self);
#endif
