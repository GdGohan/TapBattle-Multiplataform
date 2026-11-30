/* j2c v4: OnlineLobbyClient_anon4 */
#include "j2c_all.h"

void OnlineLobbyClient_anon4___init(OnlineLobbyClient_anon4 *self) {
    if (!self) return;
}

OnlineLobbyClient_anon4 *OnlineLobbyClient_anon4_new(OnlineLobbyClient *j2c_outer) {
    OnlineLobbyClient_anon4 *self = (OnlineLobbyClient_anon4 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineLobbyClient_anon4));
    if (!self) return NULL;
    self->__cls = OnlineLobbyClient_anon4_CLSID;
    self->j2c_outer = j2c_outer;
    OnlineLobbyClient_anon4___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineLobbyClient_anon4_run(OnlineLobbyClient_anon4 *self) {
    Toast_show(Toast_makeText(self->j2c_outer->ctx, "Nickname não disponível.", 1));
}

