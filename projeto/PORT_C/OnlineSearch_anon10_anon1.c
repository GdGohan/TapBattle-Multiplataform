/* j2c v4: OnlineSearch_anon10_anon1 */
#include "j2c_all.h"

void OnlineSearch_anon10_anon1___init(OnlineSearch_anon10_anon1 *self) {
    if (!self) return;
}

OnlineSearch_anon10_anon1 *OnlineSearch_anon10_anon1_new(OnlineSearch_anon10 *j2c_outer) {
    OnlineSearch_anon10_anon1 *self = (OnlineSearch_anon10_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineSearch_anon10_anon1));
    if (!self) return NULL;
    self->__cls = OnlineSearch_anon10_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    OnlineSearch_anon10_anon1___init(self);
    return self;
}

/* parcial: 1 TODO */
void OnlineSearch_anon10_anon1_run(OnlineSearch_anon10_anon1 *self) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    Dialog_dismiss(self->j2c_outer->j2c_outer->progress);
    Toast_show(Toast_makeText(self, "Failed to connect.", 1));
    J2C_TODO("metodo desconhecido", "finish");
}

