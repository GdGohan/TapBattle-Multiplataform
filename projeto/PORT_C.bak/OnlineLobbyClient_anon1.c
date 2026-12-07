/* j2c v4: OnlineLobbyClient_anon1 */
#include "j2c_all.h"

void OnlineLobbyClient_anon1___init(OnlineLobbyClient_anon1 *self) {
    if (!self) return;
}

OnlineLobbyClient_anon1 *OnlineLobbyClient_anon1_new(OnlineLobbyClient *j2c_outer, const char * j2c_cap_host, int32_t j2c_cap_port) {
    OnlineLobbyClient_anon1 *self = (OnlineLobbyClient_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineLobbyClient_anon1));
    if (!self) return NULL;
    self->__cls = OnlineLobbyClient_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    self->host = J2C_strkeep(j2c_cap_host);
    self->port = j2c_cap_port;
    OnlineLobbyClient_anon1___init(self);
    return self;
}

/* parcial: 1 TODO */
void OnlineLobbyClient_anon1_run(OnlineLobbyClient_anon1 *self) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (self->j2c_outer->lobbySocket = Socket_new());
            J2C_TODO("API externa sem esse metodo", "Socket.setSoTimeout");
            (self->j2c_outer->reader = BufferedReader_new(InputStreamReader_new(Socket_getInputStream(self->j2c_outer->lobbySocket), "UTF-8")));
            (self->j2c_outer->writer = Socket_getOutputStream(self->j2c_outer->lobbySocket));
            (self->j2c_outer->running = true);
            J2CList_clear(self->j2c_outer->onlinePlayers);
            (self->j2c_outer->waitingLogin = true);
            OnlineLobbyClient_send(self->j2c_outer, J2C_concat("LOGIN ", self->j2c_outer->nickname));
            OnlineLobbyClient_startReaderLoop(self->j2c_outer);
            OnlineLobbyClient_startPingLoop(self->j2c_outer);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                OnlineLobbyClient_closeLobby(self->j2c_outer);
            }
        }
    }
}

