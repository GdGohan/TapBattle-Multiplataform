/* j2c v4: OnlineLobbyClient (de OnlineLobbyClient.java) */
#ifndef J2C_ONLINELOBBYCLIENT_H
#define J2C_ONLINELOBBYCLIENT_H

typedef struct OnlineLobbyClient {
    int32_t __cls;
    Context * ctx;
    Handler * ui;
    Socket * lobbySocket;
    BufferedReader * reader;
    OutputStream * writer;
    bool running;
    Thread * readThread;
    const char * nickname;
    J2CList * onlinePlayers;
    Runnable * onMatchStart;
    Runnable * onPlayerListUpdated;
    Runnable * onDisconnected;
    bool waitingLogin;
    Thread * pingThread;
    Runnable * onLoginOk;
} OnlineLobbyClient;

extern OnlineLobbyClient * OnlineLobbyClient_instance;
extern const char * OnlineLobbyClient_server;
extern int32_t OnlineLobbyClient_port;
extern int32_t OnlineLobbyClient_RELAY_PORT;
extern const char * OnlineLobbyClient_CHANNEL_ID;

void OnlineLobbyClient___init(OnlineLobbyClient *self);
OnlineLobbyClient *OnlineLobbyClient_new(void);
OnlineLobbyClient * OnlineLobbyClient_getInstance(void);
void OnlineLobbyClient_setOnDisconnected(OnlineLobbyClient *self, Runnable * r);
void OnlineLobbyClient_setOnLoginOk(OnlineLobbyClient *self, Runnable * r);
void OnlineLobbyClient_setOnMatchStart(OnlineLobbyClient *self, Runnable * r);
void OnlineLobbyClient_setOnPlayerListUpdated(OnlineLobbyClient *self, Runnable * r);
J2CList * OnlineLobbyClient_getPlayers(OnlineLobbyClient *self);
bool OnlineLobbyClient_isConnected(OnlineLobbyClient *self);
void OnlineLobbyClient_start(OnlineLobbyClient *self, Context * c, const char * nick, const char * host, int32_t port);
void OnlineLobbyClient_startReaderLoop(OnlineLobbyClient *self);
void OnlineLobbyClient_handleMessage(OnlineLobbyClient *self, const char * line);
void OnlineLobbyClient_send(OnlineLobbyClient *self, const char * msg);
void OnlineLobbyClient_invite(OnlineLobbyClient *self, const char * target);
void OnlineLobbyClient_accept(OnlineLobbyClient *self, const char * from);
void OnlineLobbyClient_refuse(OnlineLobbyClient *self, const char * from);
void OnlineLobbyClient_requestList(OnlineLobbyClient *self);
void OnlineLobbyClient_startPingLoop(OnlineLobbyClient *self);
void OnlineLobbyClient_stopPingLoop(OnlineLobbyClient *self);
void OnlineLobbyClient_connectToRelayMatch(OnlineLobbyClient *self, const char * matchId);
void OnlineLobbyClient_disconnect(OnlineLobbyClient *self);
void OnlineLobbyClient_closeLobby(OnlineLobbyClient *self);
void OnlineLobbyClient__clinit(void);
#endif
