/* j2c v4: NetworkClientThread (de WifiSearch.java) */
#ifndef J2C_NETWORKCLIENTTHREAD_H
#define J2C_NETWORKCLIENTTHREAD_H

typedef struct NetworkClientThread {
    int32_t __cls;
    WifiSearch *j2c_outer;
    bool bCanceled;
    bool bServerChange;
    Context * mContext;
    InetAddress * serverAddress;
    int32_t port;
    Socket * socket;
    DataOutputStream * out;
    DataInputStream * in;
    ProgressDialog * progressDialog;
    const char * error;
    Thread *worker;
    bool cancelled;
} NetworkClientThread;


void NetworkClientThread___init(NetworkClientThread *self, Context * context, InetAddress * serverAddress, int32_t port);
void NetworkClientThread_execute(NetworkClientThread *self);
void NetworkClientThread_cancel(NetworkClientThread *self, bool mayInterrupt);
NetworkClientThread *NetworkClientThread_new(WifiSearch *j2c_outer, Context * context, InetAddress * serverAddress, int32_t port);
void NetworkClientThread_onPreExecute(NetworkClientThread *self);
const char * NetworkClientThread_doInBackground(NetworkClientThread *self, Void * voidArr);
void NetworkClientThread_onPostExecute(NetworkClientThread *self, const char * result);
void NetworkClientThread_showError(NetworkClientThread *self, const char * message);
bool NetworkClientThread_isWiFiConnection(NetworkClientThread *self);
#endif
