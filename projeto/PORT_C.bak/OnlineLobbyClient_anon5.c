/* j2c v4: OnlineLobbyClient_anon5 */
#include "j2c_all.h"

void OnlineLobbyClient_anon5___init(OnlineLobbyClient_anon5 *self) {
    if (!self) return;
}

OnlineLobbyClient_anon5 *OnlineLobbyClient_anon5_new(OnlineLobbyClient *j2c_outer) {
    OnlineLobbyClient_anon5 *self = (OnlineLobbyClient_anon5 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineLobbyClient_anon5));
    if (!self) return NULL;
    self->__cls = OnlineLobbyClient_anon5_CLSID;
    self->j2c_outer = j2c_outer;
    OnlineLobbyClient_anon5___init(self);
    return self;
}

/* parcial: 1 TODO */
void OnlineLobbyClient_anon5_run(OnlineLobbyClient_anon5 *self) {
    if (J2C_isinst((const void *)(self->j2c_outer->ctx), (int32_t)(OnlineSearch_CLSID))) {
        {
        OnlineSearch_mostrarConvite(((OnlineSearch *)(self->j2c_outer->ctx)), J2C_TODO("campo desconhecido", "from"));
        }
    }
}

