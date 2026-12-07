/* j2c v4: OnlineLobbyClient_anon6 (de OnlineLobbyClient.java) */
#ifndef J2C_ONLINELOBBYCLIENT_ANON6_H
#define J2C_ONLINELOBBYCLIENT_ANON6_H

typedef struct OnlineLobbyClient_anon6 {
    int32_t __cls;
    OnlineLobbyClient *j2c_outer;
    const char * matchId;
} OnlineLobbyClient_anon6;


void OnlineLobbyClient_anon6___init(OnlineLobbyClient_anon6 *self);
OnlineLobbyClient_anon6 *OnlineLobbyClient_anon6_new(OnlineLobbyClient *j2c_outer, const char * j2c_cap_matchId);
void OnlineLobbyClient_anon6_run(OnlineLobbyClient_anon6 *self);
#endif
