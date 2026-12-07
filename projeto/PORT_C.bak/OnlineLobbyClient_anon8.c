/* j2c v4: OnlineLobbyClient_anon8 */
#include "j2c_all.h"

void OnlineLobbyClient_anon8___init(OnlineLobbyClient_anon8 *self) {
    if (!self) return;
}

OnlineLobbyClient_anon8 *OnlineLobbyClient_anon8_new(OnlineLobbyClient *j2c_outer, const char * j2c_cap_f) {
    OnlineLobbyClient_anon8 *self = (OnlineLobbyClient_anon8 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineLobbyClient_anon8));
    if (!self) return NULL;
    self->__cls = OnlineLobbyClient_anon8_CLSID;
    self->j2c_outer = j2c_outer;
    self->f = J2C_strkeep(j2c_cap_f);
    OnlineLobbyClient_anon8___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineLobbyClient_anon8_run(OnlineLobbyClient_anon8 *self) {
    OnlineLobbyClient_send(self->j2c_outer, J2C_concat("ACCEPT ", self->f));
}

