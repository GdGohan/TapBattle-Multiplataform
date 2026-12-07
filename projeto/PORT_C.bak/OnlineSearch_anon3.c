/* j2c v4: OnlineSearch_anon3 */
#include "j2c_all.h"

void OnlineSearch_anon3___init(OnlineSearch_anon3 *self) {
    if (!self) return;
}

OnlineSearch_anon3 *OnlineSearch_anon3_new(OnlineSearch *j2c_outer) {
    OnlineSearch_anon3 *self = (OnlineSearch_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineSearch_anon3));
    if (!self) return NULL;
    self->__cls = OnlineSearch_anon3_CLSID;
    self->j2c_outer = j2c_outer;
    OnlineSearch_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineSearch_anon3_run(OnlineSearch_anon3 *self) {
    OnlineSearch_reloadPlayerList(self->j2c_outer);
}

