/* j2c v4: OnlineSearch_anon7 */
#include "j2c_all.h"

void OnlineSearch_anon7___init(OnlineSearch_anon7 *self) {
    if (!self) return;
}

OnlineSearch_anon7 *OnlineSearch_anon7_new(OnlineSearch *j2c_outer, EditText * j2c_cap_input) {
    OnlineSearch_anon7 *self = (OnlineSearch_anon7 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineSearch_anon7));
    if (!self) return NULL;
    self->__cls = OnlineSearch_anon7_CLSID;
    self->j2c_outer = j2c_outer;
    self->input = j2c_cap_input;
    OnlineSearch_anon7___init(self);
    return self;
}

/* parcial: 3 TODO */
void OnlineSearch_anon7_onClick(OnlineSearch_anon7 *self, DialogInterface * dialog, int32_t which) {
    const char * nick = J2C_TODO("metodo de objeto sem tipo", "trim");
    if ((Str_len(nick) < 3)) {
        {
        Toast_show(Toast_makeText(self->j2c_outer, "Nicknames must have at least 3 letters.", 0));
        OnlineSearch_showNicknameDialog(self->j2c_outer);
        return;
        }
    }
    if ((Str_len(nick) > 12)) {
        {
        Toast_show(Toast_makeText(self->j2c_outer, "Nicknames must have a maximum of 12 characters.", 0));
        OnlineSearch_showNicknameDialog(self->j2c_outer);
        return;
        }
    }
    OnlineSearch_iniciarLobby(self->j2c_outer, nick);
}

