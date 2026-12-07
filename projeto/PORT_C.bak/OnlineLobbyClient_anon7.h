/* j2c v4: OnlineLobbyClient_anon7 (de OnlineLobbyClient.java) */
#ifndef J2C_ONLINELOBBYCLIENT_ANON7_H
#define J2C_ONLINELOBBYCLIENT_ANON7_H

typedef struct OnlineLobbyClient_anon7 {
    int32_t __cls;
    OnlineLobbyClient *j2c_outer;
    const char * target;
} OnlineLobbyClient_anon7;


void OnlineLobbyClient_anon7___init(OnlineLobbyClient_anon7 *self);
OnlineLobbyClient_anon7 *OnlineLobbyClient_anon7_new(OnlineLobbyClient *j2c_outer, const char * j2c_cap_target);
void OnlineLobbyClient_anon7_run(OnlineLobbyClient_anon7 *self);
#endif
