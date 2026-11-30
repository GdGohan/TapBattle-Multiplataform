/* j2c v4: OnlineSearch_anon9 */
#include "j2c_all.h"

void OnlineSearch_anon9___init(OnlineSearch_anon9 *self) {
    if (!self) return;
}

OnlineSearch_anon9 *OnlineSearch_anon9_new(OnlineSearch *j2c_outer) {
    OnlineSearch_anon9 *self = (OnlineSearch_anon9 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineSearch_anon9));
    if (!self) return NULL;
    self->__cls = OnlineSearch_anon9_CLSID;
    self->j2c_outer = j2c_outer;
    OnlineSearch_anon9___init(self);
    return self;
}

/* parcial: 1 TODO */
void OnlineSearch_anon9_run(OnlineSearch_anon9 *self) {
    J2C_TODO("metodo desconhecido", "runOnUiThread");
}

