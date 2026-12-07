/* j2c v4: OnlineLobbyClient_anon9 */
#include "j2c_all.h"

void OnlineLobbyClient_anon9___init(OnlineLobbyClient_anon9 *self) {
    if (!self) return;
}

OnlineLobbyClient_anon9 *OnlineLobbyClient_anon9_new(OnlineLobbyClient *j2c_outer, const char * j2c_cap_f) {
    OnlineLobbyClient_anon9 *self = (OnlineLobbyClient_anon9 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineLobbyClient_anon9));
    if (!self) return NULL;
    self->__cls = OnlineLobbyClient_anon9_CLSID;
    self->j2c_outer = j2c_outer;
    self->f = J2C_strkeep(j2c_cap_f);
    OnlineLobbyClient_anon9___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineLobbyClient_anon9_run(OnlineLobbyClient_anon9 *self) {
    OnlineLobbyClient_send(self->j2c_outer, J2C_concat("REFUSE ", self->f));
}

