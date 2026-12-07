/* j2c v4: OnlineSearch_anon1 */
#include "j2c_all.h"

void OnlineSearch_anon1___init(OnlineSearch_anon1 *self) {
    if (!self) return;
}

OnlineSearch_anon1 *OnlineSearch_anon1_new(OnlineSearch *j2c_outer) {
    OnlineSearch_anon1 *self = (OnlineSearch_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineSearch_anon1));
    if (!self) return NULL;
    self->__cls = OnlineSearch_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    OnlineSearch_anon1___init(self);
    return self;
}

/* parcial: 3 TODO */
void OnlineSearch_anon1_run(OnlineSearch_anon1 *self) {
    J2C_TODO("metodo desconhecido", "setResult");
    J2C_TODO("metodo desconhecido", "finish");
}

