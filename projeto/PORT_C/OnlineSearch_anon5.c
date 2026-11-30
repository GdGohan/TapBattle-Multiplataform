/* j2c v4: OnlineSearch_anon5 */
#include "j2c_all.h"

void OnlineSearch_anon5___init(OnlineSearch_anon5 *self) {
    if (!self) return;
}

OnlineSearch_anon5 *OnlineSearch_anon5_new(OnlineSearch *j2c_outer) {
    OnlineSearch_anon5 *self = (OnlineSearch_anon5 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineSearch_anon5));
    if (!self) return NULL;
    self->__cls = OnlineSearch_anon5_CLSID;
    self->j2c_outer = j2c_outer;
    OnlineSearch_anon5___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineSearch_anon5_onClick(OnlineSearch_anon5 *self, View * v) {
    OnlineLobbyClient_requestList(self->j2c_outer->client);
    OnlineSearch_reloadPlayerList(self->j2c_outer);
    Toast_show(Toast_makeText(self->j2c_outer, "Updating list...", 0));
}

