/* j2c v4: Video_anon6_anon1_anon3 */
#include "j2c_all.h"

void Video_anon6_anon1_anon3___init(Video_anon6_anon1_anon3 *self) {
    if (!self) return;
}

Video_anon6_anon1_anon3 *Video_anon6_anon1_anon3_new(Video_anon6_anon1 *j2c_outer, Dialog * j2c_cap_dialog) {
    Video_anon6_anon1_anon3 *self = (Video_anon6_anon1_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(Video_anon6_anon1_anon3));
    if (!self) return NULL;
    self->__cls = Video_anon6_anon1_anon3_CLSID;
    self->j2c_outer = j2c_outer;
    self->dialog = j2c_cap_dialog;
    Video_anon6_anon1_anon3___init(self);
    return self;
}

/* parcial: 3 TODO */
void Video_anon6_anon1_anon3_onClick(Video_anon6_anon1_anon3 *self, View * v) {
    j2c_virt_dismiss_0((void *)(self->dialog));
    (J2C_TODO("campo desconhecido", "dialogshow") = false);
    (J2C_TODO("campo desconhecido", "pausegm") = false);
    (J2C_TODO("campo desconhecido", "dialogisshow") = false);
    (SoundEffect_BGSE = "");
    (SoundEffect_SEBG = (-1));
}

