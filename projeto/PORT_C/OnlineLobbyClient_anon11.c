/* j2c v4: OnlineLobbyClient_anon11 */
#include "j2c_all.h"

void OnlineLobbyClient_anon11___init(OnlineLobbyClient_anon11 *self) {
    if (!self) return;
}

OnlineLobbyClient_anon11 *OnlineLobbyClient_anon11_new(OnlineLobbyClient *j2c_outer) {
    OnlineLobbyClient_anon11 *self = (OnlineLobbyClient_anon11 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineLobbyClient_anon11));
    if (!self) return NULL;
    self->__cls = OnlineLobbyClient_anon11_CLSID;
    self->j2c_outer = j2c_outer;
    OnlineLobbyClient_anon11___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineLobbyClient_anon11_run(OnlineLobbyClient_anon11 *self) {
    while (self->j2c_outer->running) {
        {
        OnlineLobbyClient_send(self->j2c_outer, "PING");
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        Thread_sleep(4000);
        }
    }
}

