/* j2c v4: OnlineSearch (de OnlineSearch.java) */
#ifndef J2C_ONLINESEARCH_H
#define J2C_ONLINESEARCH_H

typedef struct OnlineSearch {
    int32_t __cls;
    ProgressDialog * progress;
    ArrayAdapter * adapter;
    ListView * list;
    Button * btReload;
    Button * btAccept;
    TextView * tvInvite;
    OnlineLobbyClient * client;
} OnlineSearch;


void OnlineSearch___init(OnlineSearch *self);
OnlineSearch *OnlineSearch_new(void);
void OnlineSearch_onCreate(OnlineSearch *self, Bundle * savedInstanceState);
void OnlineSearch_showNicknameDialog(OnlineSearch *self);
void OnlineSearch_mostrarConvite(OnlineSearch *self, const char * from);
void OnlineSearch_iniciarLobby(OnlineSearch *self, const char * nick);
void OnlineSearch_reloadPlayerList(OnlineSearch *self);
void OnlineSearch_onBackPressed(OnlineSearch *self);
void OnlineSearch_onStop(OnlineSearch *self);
void OnlineSearch_onDestroy(OnlineSearch *self);
#endif
