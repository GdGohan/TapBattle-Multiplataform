/* j2c v4: OnlineSearch_anon11 */
#include "j2c_all.h"

void OnlineSearch_anon11___init(OnlineSearch_anon11 *self) {
    if (!self) return;
}

OnlineSearch_anon11 *OnlineSearch_anon11_new(OnlineSearch *j2c_outer) {
    OnlineSearch_anon11 *self = (OnlineSearch_anon11 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineSearch_anon11));
    if (!self) return NULL;
    self->__cls = OnlineSearch_anon11_CLSID;
    self->j2c_outer = j2c_outer;
    OnlineSearch_anon11___init(self);
    return self;
}

/* parcial: 1 TODO */
void OnlineSearch_anon11_onClick(OnlineSearch_anon11 *self, DialogInterface * dialog, int32_t which) {
    OnlineLobbyClient_disconnect(self->j2c_outer->client);
    J2C_TODO("metodo desconhecido", "finish");
}

