/* j2c v4: OnlineLobbyClient_anon1 (de OnlineLobbyClient.java) */
#ifndef J2C_ONLINELOBBYCLIENT_ANON1_H
#define J2C_ONLINELOBBYCLIENT_ANON1_H

typedef struct OnlineLobbyClient_anon1 {
    int32_t __cls;
    OnlineLobbyClient *j2c_outer;
    const char * host;
    int32_t port;
} OnlineLobbyClient_anon1;


void OnlineLobbyClient_anon1___init(OnlineLobbyClient_anon1 *self);
OnlineLobbyClient_anon1 *OnlineLobbyClient_anon1_new(OnlineLobbyClient *j2c_outer, const char * j2c_cap_host, int32_t j2c_cap_port);
void OnlineLobbyClient_anon1_run(OnlineLobbyClient_anon1 *self);
#endif
