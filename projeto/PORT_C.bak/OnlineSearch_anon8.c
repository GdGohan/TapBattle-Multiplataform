/* j2c v4: OnlineSearch_anon8 */
#include "j2c_all.h"

void OnlineSearch_anon8___init(OnlineSearch_anon8 *self) {
    if (!self) return;
}

OnlineSearch_anon8 *OnlineSearch_anon8_new(OnlineSearch *j2c_outer) {
    OnlineSearch_anon8 *self = (OnlineSearch_anon8 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineSearch_anon8));
    if (!self) return NULL;
    self->__cls = OnlineSearch_anon8_CLSID;
    self->j2c_outer = j2c_outer;
    OnlineSearch_anon8___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineSearch_anon8_run(OnlineSearch_anon8 *self) {
    View_setVisibility(self->j2c_outer->tvInvite, 8);
    View_setVisibility(self->j2c_outer->btAccept, 8);
}

