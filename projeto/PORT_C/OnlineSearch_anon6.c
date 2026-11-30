/* j2c v4: OnlineSearch_anon6 */
#include "j2c_all.h"

void OnlineSearch_anon6___init(OnlineSearch_anon6 *self) {
    if (!self) return;
}

OnlineSearch_anon6 *OnlineSearch_anon6_new(OnlineSearch *j2c_outer) {
    OnlineSearch_anon6 *self = (OnlineSearch_anon6 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineSearch_anon6));
    if (!self) return NULL;
    self->__cls = OnlineSearch_anon6_CLSID;
    self->j2c_outer = j2c_outer;
    OnlineSearch_anon6___init(self);
    return self;
}

/* parcial: 5 TODO */
void OnlineSearch_anon6_onClick(OnlineSearch_anon6 *self, View * v) {
    const char * from = ((const char *)(J2C_TODO("API externa sem esse metodo", "Button.getTag")));
    if ((from != NULL)) {
        {
        OnlineLobbyClient_accept(self->j2c_outer->client, from);
        }
    }
    TextView * tvInvite = J2C_TODO("metodo desconhecido", "findViewById");
    View_setVisibility(tvInvite, 8);
    View_setVisibility(self->j2c_outer->btAccept, 8);
    Toast_show(Toast_makeText(self->j2c_outer, "Invitation accepted!", 0));
}

