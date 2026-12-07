/* j2c v4: OnlineLobbyClient */
#include "j2c_all.h"

OnlineLobbyClient * OnlineLobbyClient_instance;
const char * OnlineLobbyClient_server;
int32_t OnlineLobbyClient_port;
int32_t OnlineLobbyClient_RELAY_PORT;
const char * OnlineLobbyClient_CHANNEL_ID;
void OnlineLobbyClient___init(OnlineLobbyClient *self) {
    if (!self) return;
    (self->ui = Handler_new(Looper_getMainLooper()));
}

OnlineLobbyClient *OnlineLobbyClient_new(void) {
    OnlineLobbyClient *self = (OnlineLobbyClient *)J2C_OBJECT_CALLOC(1, sizeof(OnlineLobbyClient));
    if (!self) return NULL;
    self->__cls = OnlineLobbyClient_CLSID;
    self->running = false;
    self->onlinePlayers = J2CList_new();
    self->onMatchStart = NULL;
    self->onPlayerListUpdated = NULL;
    self->onDisconnected = NULL;
    self->waitingLogin = false;
    self->pingThread = NULL;
    OnlineLobbyClient___init(self);
    return self;
}

/* completo: 0 TODO */
OnlineLobbyClient * OnlineLobbyClient_getInstance(void) {
    if ((OnlineLobbyClient_instance == NULL)) {
        (OnlineLobbyClient_instance = OnlineLobbyClient_new());
    }
    return OnlineLobbyClient_instance;
}

/* completo: 0 TODO */
void OnlineLobbyClient_setOnDisconnected(OnlineLobbyClient *self, Runnable * r) {
    (self->onDisconnected = r);
}

/* completo: 0 TODO */
void OnlineLobbyClient_setOnLoginOk(OnlineLobbyClient *self, Runnable * r) {
    (self->onLoginOk = r);
}

/* completo: 0 TODO */
void OnlineLobbyClient_setOnMatchStart(OnlineLobbyClient *self, Runnable * r) {
    (self->onMatchStart = r);
}

/* completo: 0 TODO */
void OnlineLobbyClient_setOnPlayerListUpdated(OnlineLobbyClient *self, Runnable * r) {
    (self->onPlayerListUpdated = r);
}

/* completo: 0 TODO */
J2CList * OnlineLobbyClient_getPlayers(OnlineLobbyClient *self) {
    return J2CList_newCap(self->onlinePlayers);
}

/* parcial: 1 TODO */
bool OnlineLobbyClient_isConnected(OnlineLobbyClient *self) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    return (((self->running && (self->lobbySocket != NULL)) && Socket_isConnected(self->lobbySocket)) && (!J2C_TODO("API externa sem esse metodo", "Socket.isClosed")));
}

/* parcial: 1 TODO */
void OnlineLobbyClient_start(OnlineLobbyClient *self, Context * c, const char * nick, const char * host, int32_t port) {
    (self->ctx = c);
    (self->nickname = J2C_strkeep(nick));
    Thread * t = Thread_new((Task)j2c_tramp_Task_run_0, (void *)(OnlineLobbyClient_anon1_new(self, host, port)));
    J2C_TODO("API externa sem esse metodo", "Thread.setDaemon");
    Thread_start(t);
}

/* parcial: 1 TODO */
void OnlineLobbyClient_startReaderLoop(OnlineLobbyClient *self) {
    (self->readThread = Thread_new((Task)j2c_tramp_Task_run_0, (void *)(OnlineLobbyClient_anon2_new(self))));
    J2C_TODO("API externa sem esse metodo", "Thread.setDaemon");
    Thread_start(self->readThread);
}

/* completo: 0 TODO */
void OnlineLobbyClient_handleMessage(OnlineLobbyClient *self, const char * line) {
    if (Str_eq(line, "LOGIN_PENDING")) {
        return;
    }
    if (Str_startsWith(line, "LOGIN_OK")) {
        {
        (self->waitingLogin = false);
        if ((self->onLoginOk != NULL)) {
            j2c_virt_run_0((void *)(self->onLoginOk));
        }
        Thread_start(Thread_new((Task)j2c_tramp_Task_run_0, (void *)(OnlineLobbyClient_anon3_new(self))));
        return;
        }
    }
    if (Str_startsWith(line, "LOGIN_FAIL")) {
        {
        (self->waitingLogin = false);
        OnlineLobbyClient_stopPingLoop(self);
        Handler_post(self->ui, (Runnable)OnlineLobbyClient_anon4_run, OnlineLobbyClient_anon4_new(self));
        OnlineLobbyClient_closeLobby(self);
        return;
        }
    }
    if (Str_eq(line, "BEGIN_LIST")) {
        {
        J2CList_clear(self->onlinePlayers);
        return;
        }
    }
    if (Str_startsWith(line, "PLAYER ")) {
        {
        const char * name = Str_trim(Str_sub(line, 7));
        if ((Str_len(name) > 0)) {
            {
            if ((!J2CList_containsK(self->onlinePlayers, ((const void *)(name)), J2C_K_STR))) {
                {
                J2CList_add(self->onlinePlayers, (void *)(J2C_strkeep(name)));
                }
            }
            }
        }
        return;
        }
    }
    if (Str_eq(line, "END_LIST")) {
        {
        if ((self->onPlayerListUpdated != NULL)) {
            Handler_post(self->ui, (Runnable)j2c_tramp_Runnable_run_0, self->onPlayerListUpdated);
        }
        return;
        }
    }
    if (Str_startsWith(line, "INVITE_FROM")) {
        {
        const char * from = Str_trim(Str_sub(line, 12));
        OnlineManajer_setOnlineRole(OnlineManajer_getInstance(), false);
        Handler_post(self->ui, (Runnable)OnlineLobbyClient_anon5_run, OnlineLobbyClient_anon5_new(self));
        return;
        }
    }
    if (Str_startsWith(line, "START")) {
        {
        const char * matchId = Str_trim(Str_sub(line, 5));
        Thread_start(Thread_new((Task)j2c_tramp_Task_run_0, (void *)(OnlineLobbyClient_anon6_new(self, matchId))));
        return;
        }
    }
    if (Str_eq(line, "PONG")) {
        {
        OnlineLobbyClient_requestList(self);
        return;
        }
    }
}

/* completo: 0 TODO */
void OnlineLobbyClient_send(OnlineLobbyClient *self, const char * msg) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if ((self->writer != NULL)) {
        {
        OutputStream_writeArray(self->writer, J2C_concat(msg, "\n"));
        OutputStream_flush(self->writer);
        }
    }
}

/* completo: 0 TODO */
void OnlineLobbyClient_invite(OnlineLobbyClient *self, const char * target) {
    OnlineManajer_setOnlineRole(OnlineManajer_getInstance(), true);
    Thread_start(Thread_new((Task)j2c_tramp_Task_run_0, (void *)(OnlineLobbyClient_anon7_new(self, target))));
}

/* completo: 0 TODO */
void OnlineLobbyClient_accept(OnlineLobbyClient *self, const char * from) {
    const char * f = from;
    Thread_start(Thread_new((Task)j2c_tramp_Task_run_0, (void *)(OnlineLobbyClient_anon8_new(self, f))));
}

/* completo: 0 TODO */
void OnlineLobbyClient_refuse(OnlineLobbyClient *self, const char * from) {
    const char * f = from;
    Thread_start(Thread_new((Task)j2c_tramp_Task_run_0, (void *)(OnlineLobbyClient_anon9_new(self, f))));
}

/* completo: 0 TODO */
void OnlineLobbyClient_requestList(OnlineLobbyClient *self) {
    Thread_start(Thread_new((Task)j2c_tramp_Task_run_0, (void *)(OnlineLobbyClient_anon10_new(self))));
}

/* parcial: 2 TODO */
void OnlineLobbyClient_startPingLoop(OnlineLobbyClient *self) {
    if (((self->pingThread != NULL) && J2C_TODO("API externa sem esse metodo", "Thread.isAlive"))) {
        return;
    }
    (self->pingThread = Thread_new((Task)j2c_tramp_Task_run_0, (void *)(OnlineLobbyClient_anon11_new(self))));
    J2C_TODO("API externa sem esse metodo", "Thread.setDaemon");
    Thread_start(self->pingThread);
}

/* parcial: 1 TODO */
void OnlineLobbyClient_stopPingLoop(OnlineLobbyClient *self) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    J2C_TODO("API externa sem esse metodo", "Thread.interrupt");
    (self->pingThread = NULL);
}

/* parcial: 4 TODO */
void OnlineLobbyClient_connectToRelayMatch(OnlineLobbyClient *self, const char * matchId) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            Socket * relay = Socket_new();
            J2C_TODO("API externa sem esse metodo", "Socket.setReceiveBufferSize");
            J2C_TODO("API externa sem esse metodo", "Socket.setTcpNoDelay");
            PrintWriter * pw = J2C_TODO("new de classe externa", "PrintWriter");
            j2c_virt_println_1((void *)(pw), J2C_concat("JOIN ", matchId));
            OnlineManajer * bm = OnlineManajer_getInstance();
            bool role = OnlineManajer_getOnlineRole(bm);
            ConnectionManajer_setSocket2(bm, relay, role);
            OnlineManajer_start(bm);
            GlobalWork * gw = Utility_GetGlobalWork();
            if ((gw != NULL)) {
                {
                (gw->iBluetoothOK = 1);
                }
            }
            if ((self->onMatchStart != NULL)) {
                {
                Handler_post(self->ui, (Runnable)j2c_tramp_Runnable_run_0, self->onMatchStart);
                }
            }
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
void OnlineLobbyClient_disconnect(OnlineLobbyClient *self) {
    OnlineLobbyClient_stopPingLoop(self);
    OnlineLobbyClient_closeLobby(self);
}

/* completo: 0 TODO */
void OnlineLobbyClient_closeLobby(OnlineLobbyClient *self) {
    bool wasRunning = self->running;
    (self->running = false);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if ((self->lobbySocket != NULL)) {
        Socket_close(self->lobbySocket);
    }
    (self->lobbySocket = NULL);
    (self->reader = NULL);
    (self->writer = NULL);
    (self->waitingLogin = false);
    J2CList_clear(self->onlinePlayers);
    if (wasRunning) {
        {
        if ((self->onDisconnected != NULL)) {
            Handler_post(self->ui, (Runnable)j2c_tramp_Runnable_run_0, self->onDisconnected);
        }
        }
    }
}

void OnlineLobbyClient__clinit(void) {
    OnlineLobbyClient_server = "server.dbtapz.com.br";
    OnlineLobbyClient_port = 5000;
    OnlineLobbyClient_RELAY_PORT = 7000;
    OnlineLobbyClient_CHANNEL_ID = "online_lobby_channel";
}

