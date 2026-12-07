/* j2c v4: OnlineLobbyClient_anon6 */
#include "j2c_all.h"

void OnlineLobbyClient_anon6___init(OnlineLobbyClient_anon6 *self) {
    if (!self) return;
}

OnlineLobbyClient_anon6 *OnlineLobbyClient_anon6_new(OnlineLobbyClient *j2c_outer, const char * j2c_cap_matchId) {
    OnlineLobbyClient_anon6 *self = (OnlineLobbyClient_anon6 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineLobbyClient_anon6));
    if (!self) return NULL;
    self->__cls = OnlineLobbyClient_anon6_CLSID;
    self->j2c_outer = j2c_outer;
    self->matchId = J2C_strkeep(j2c_cap_matchId);
    OnlineLobbyClient_anon6___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineLobbyClient_anon6_run(OnlineLobbyClient_anon6 *self) {
    OnlineLobbyClient_connectToRelayMatch(self->j2c_outer, self->matchId);
}

