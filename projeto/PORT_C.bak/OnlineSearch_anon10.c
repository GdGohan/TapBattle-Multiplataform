/* j2c v4: OnlineSearch_anon10 */
#include "j2c_all.h"

void OnlineSearch_anon10___init(OnlineSearch_anon10 *self) {
    if (!self) return;
}

OnlineSearch_anon10 *OnlineSearch_anon10_new(OnlineSearch *j2c_outer, OnlineLobbyClient * j2c_cap_client) {
    OnlineSearch_anon10 *self = (OnlineSearch_anon10 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineSearch_anon10));
    if (!self) return NULL;
    self->__cls = OnlineSearch_anon10_CLSID;
    self->j2c_outer = j2c_outer;
    self->client = j2c_cap_client;
    OnlineSearch_anon10___init(self);
    return self;
}

/* parcial: 1 TODO */
void OnlineSearch_anon10_run(OnlineSearch_anon10 *self) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    Thread_sleep(8000);
    if ((!OnlineLobbyClient_isConnected(self->client))) {
        {
        J2C_TODO("metodo desconhecido", "runOnUiThread");
        }
    }
}

