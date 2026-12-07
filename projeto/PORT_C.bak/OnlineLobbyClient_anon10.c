/* j2c v4: OnlineLobbyClient_anon10 */
#include "j2c_all.h"

void OnlineLobbyClient_anon10___init(OnlineLobbyClient_anon10 *self) {
    if (!self) return;
}

OnlineLobbyClient_anon10 *OnlineLobbyClient_anon10_new(OnlineLobbyClient *j2c_outer) {
    OnlineLobbyClient_anon10 *self = (OnlineLobbyClient_anon10 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineLobbyClient_anon10));
    if (!self) return NULL;
    self->__cls = OnlineLobbyClient_anon10_CLSID;
    self->j2c_outer = j2c_outer;
    OnlineLobbyClient_anon10___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineLobbyClient_anon10_run(OnlineLobbyClient_anon10 *self) {
    OnlineLobbyClient_send(self->j2c_outer, "LIST");
}

