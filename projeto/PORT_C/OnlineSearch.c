/* j2c v4: OnlineSearch */
#include "j2c_all.h"

void OnlineSearch___init(OnlineSearch *self) {
    if (!self) return;
}

OnlineSearch *OnlineSearch_new(void) {
    OnlineSearch *self = (OnlineSearch *)J2C_OBJECT_CALLOC(1, sizeof(OnlineSearch));
    if (!self) return NULL;
    self->__cls = OnlineSearch_CLSID;
    OnlineSearch___init(self);
    return self;
}

/* parcial: 23 TODO */
void OnlineSearch_onCreate(OnlineSearch *self, Bundle * savedInstanceState) {
    J2C_TODO("super sem base traduzida");
    J2C_TODO("metodo desconhecido", "setContentView");
    (self->list = J2C_TODO("metodo desconhecido", "findViewById"));
    (self->btReload = J2C_TODO("metodo desconhecido", "findViewById"));
    (self->tvInvite = J2C_TODO("metodo desconhecido", "findViewById"));
    (self->btAccept = J2C_TODO("metodo desconhecido", "findViewById"));
    View_setVisibility(self->tvInvite, 8);
    View_setVisibility(self->btAccept, 8);
    (self->adapter = ArrayAdapter_new());
    ListView_setAdapter(self->list, self->adapter);
    (self->client = OnlineLobbyClient_getInstance());
    OnlineLobbyClient_setOnMatchStart(self->client, OnlineSearch_anon1_new(self));
    OnlineLobbyClient_setOnDisconnected(self->client, OnlineSearch_anon2_new(self));
    OnlineLobbyClient_requestList(self->client);
    OnlineLobbyClient_setOnPlayerListUpdated(self->client, OnlineSearch_anon3_new(self));
    ListView_setOnItemClickListener(self->list, (OnItemClickCb)j2c_tramp_OnItemClickCb_onItemClick_3, (void *)(OnlineSearch_anon4_new(self)));
    View_setOnClickListener(self->btReload, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(OnlineSearch_anon5_new(self)));
    View_setOnClickListener(self->btAccept, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(OnlineSearch_anon6_new(self)));
    OnlineSearch_showNicknameDialog(self);
}

/* parcial: 5 TODO */
void OnlineSearch_showNicknameDialog(OnlineSearch *self) {
    EditText * input = EditText_new();
    EditText_setHint(input, "Enter your nickname");
    TextView_setSingleLine(input, true);
    J2C_TODO("metodo de objeto sem tipo", "show");
}

/* completo: 0 TODO */
void OnlineSearch_mostrarConvite(OnlineSearch *self, const char * from) {
    TextView_setText(self->tvInvite, J2C_concat("Invitation from: ", from));
    View_setVisibility(self->tvInvite, 0);
    View_setVisibility(self->btAccept, 0);
    View_setTag(self->btAccept, from);
    View_postDelayed(self->tvInvite, (Task)j2c_tramp_Task_run_0, (void *)(OnlineSearch_anon8_new(self)), 7000);
}

/* parcial: 2 TODO */
void OnlineSearch_iniciarLobby(OnlineSearch *self, const char * nick) {
    (self->progress = Dialog_new(self));
    J2C_TODO("API externa sem esse metodo", "ProgressDialog.setTitle");
    ProgressDialog_setMessage(self->progress, "Connecting to the server...");
    J2C_TODO("API externa sem esse metodo", "ProgressDialog.setIndeterminate");
    Dialog_setCancelable(self->progress, false);
    Dialog_show(self->progress);
    OnlineLobbyClient * client = OnlineLobbyClient_getInstance();
    OnlineLobbyClient_setOnLoginOk(client, OnlineSearch_anon9_new(self));
    OnlineLobbyClient_start(client, self, nick, OnlineLobbyClient_server, OnlineLobbyClient_port);
    Thread_start(Thread_new((Task)j2c_tramp_Task_run_0, (void *)(OnlineSearch_anon10_new(self, client))));
}

/* parcial: 1 TODO */
void OnlineSearch_reloadPlayerList(OnlineSearch *self) {
    J2CList * players = OnlineLobbyClient_getPlayers(self->client);
    ArrayAdapter_clear(self->adapter);
    if ((players != NULL)) {
        {
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(players); j2c_iNone++) {
            const char * p = (const char *)J2CList_get(players, j2c_iNone);
            ArrayAdapter_add(self->adapter, p);
        }
        }
    }
    J2C_TODO("API externa sem esse metodo", "ArrayAdapter.notifyDataSetChanged");
}

/* parcial: 5 TODO */
void OnlineSearch_onBackPressed(OnlineSearch *self) {
    J2C_TODO("metodo de objeto sem tipo", "show");
}

/* parcial: 1 TODO */
void OnlineSearch_onStop(OnlineSearch *self) {
    J2C_TODO("super sem base traduzida");
}

/* parcial: 1 TODO */
void OnlineSearch_onDestroy(OnlineSearch *self) {
    OnlineLobbyClient_disconnect(self->client);
    J2C_TODO("super sem base traduzida");
}

