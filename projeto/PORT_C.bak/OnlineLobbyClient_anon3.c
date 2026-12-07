/* j2c v4: OnlineLobbyClient_anon3 */
#include "j2c_all.h"

void OnlineLobbyClient_anon3___init(OnlineLobbyClient_anon3 *self) {
    if (!self) return;
}

OnlineLobbyClient_anon3 *OnlineLobbyClient_anon3_new(OnlineLobbyClient *j2c_outer) {
    OnlineLobbyClient_anon3 *self = (OnlineLobbyClient_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineLobbyClient_anon3));
    if (!self) return NULL;
    self->__cls = OnlineLobbyClient_anon3_CLSID;
    self->j2c_outer = j2c_outer;
    OnlineLobbyClient_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineLobbyClient_anon3_run(OnlineLobbyClient_anon3 *self) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    Thread_sleep(150);
    OnlineLobbyClient_requestList(self->j2c_outer);
}

