/* j2c v4: Video_anon5_anon1 */
#include "j2c_all.h"

void Video_anon5_anon1___init(Video_anon5_anon1 *self) {
    if (!self) return;
}

Video_anon5_anon1 *Video_anon5_anon1_new(Video_anon5 *j2c_outer) {
    Video_anon5_anon1 *self = (Video_anon5_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(Video_anon5_anon1));
    if (!self) return NULL;
    self->__cls = Video_anon5_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    Video_anon5_anon1___init(self);
    return self;
}

/* parcial: 2 TODO */
void Video_anon5_anon1_run(Video_anon5_anon1 *self) {
    (J2C_TODO("campo desconhecido", "pausegm") = false);
    (J2C_TODO("campo desconhecido", "dialogisshow") = false);
    (SoundEffect_BGSE = "");
    (SoundEffect_SEBG = (-1));
}

