/* j2c v4: OnlineSearch_anon4 */
#include "j2c_all.h"

void OnlineSearch_anon4___init(OnlineSearch_anon4 *self) {
    if (!self) return;
}

OnlineSearch_anon4 *OnlineSearch_anon4_new(OnlineSearch *j2c_outer) {
    OnlineSearch_anon4 *self = (OnlineSearch_anon4 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineSearch_anon4));
    if (!self) return NULL;
    self->__cls = OnlineSearch_anon4_CLSID;
    self->j2c_outer = j2c_outer;
    OnlineSearch_anon4___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineSearch_anon4_onItemClick(OnlineSearch_anon4 *self, AdapterView * parent, View * view, int32_t position, int64_t id) {
    const char * alvo = ArrayAdapter_getItem(self->j2c_outer->adapter, position);
    if ((alvo != NULL)) {
        {
        OnlineLobbyClient_invite(self->j2c_outer->client, alvo);
        Toast_show(Toast_makeText(self->j2c_outer, "Invitation sent!", 0));
        }
    }
}

