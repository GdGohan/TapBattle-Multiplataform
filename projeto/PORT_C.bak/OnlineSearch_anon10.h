/* j2c v4: OnlineSearch_anon10 (de OnlineSearch.java) */
#ifndef J2C_ONLINESEARCH_ANON10_H
#define J2C_ONLINESEARCH_ANON10_H

typedef struct OnlineSearch_anon10 {
    int32_t __cls;
    OnlineSearch *j2c_outer;
    OnlineLobbyClient * client;
} OnlineSearch_anon10;


void OnlineSearch_anon10___init(OnlineSearch_anon10 *self);
OnlineSearch_anon10 *OnlineSearch_anon10_new(OnlineSearch *j2c_outer, OnlineLobbyClient * j2c_cap_client);
void OnlineSearch_anon10_run(OnlineSearch_anon10 *self);
#endif
