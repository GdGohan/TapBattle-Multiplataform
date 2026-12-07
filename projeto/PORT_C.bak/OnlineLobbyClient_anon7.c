/* j2c v4: OnlineLobbyClient_anon7 */
#include "j2c_all.h"

void OnlineLobbyClient_anon7___init(OnlineLobbyClient_anon7 *self) {
    if (!self) return;
}

OnlineLobbyClient_anon7 *OnlineLobbyClient_anon7_new(OnlineLobbyClient *j2c_outer, const char * j2c_cap_target) {
    OnlineLobbyClient_anon7 *self = (OnlineLobbyClient_anon7 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineLobbyClient_anon7));
    if (!self) return NULL;
    self->__cls = OnlineLobbyClient_anon7_CLSID;
    self->j2c_outer = j2c_outer;
    self->target = J2C_strkeep(j2c_cap_target);
    OnlineLobbyClient_anon7___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineLobbyClient_anon7_run(OnlineLobbyClient_anon7 *self) {
    OnlineLobbyClient_send(self->j2c_outer, J2C_concat("INVITE ", self->target));
}

