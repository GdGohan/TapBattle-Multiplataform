/* j2c v4: OnlineSearch_anon2 */
#include "j2c_all.h"

void OnlineSearch_anon2___init(OnlineSearch_anon2 *self) {
    if (!self) return;
}

OnlineSearch_anon2 *OnlineSearch_anon2_new(OnlineSearch *j2c_outer) {
    OnlineSearch_anon2 *self = (OnlineSearch_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineSearch_anon2));
    if (!self) return NULL;
    self->__cls = OnlineSearch_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    OnlineSearch_anon2___init(self);
    return self;
}

/* parcial: 1 TODO */
void OnlineSearch_anon2_run(OnlineSearch_anon2 *self) {
    Toast_show(Toast_makeText(self->j2c_outer, "Lobby connection lost!", 1));
    J2C_TODO("metodo desconhecido", "finish");
}

