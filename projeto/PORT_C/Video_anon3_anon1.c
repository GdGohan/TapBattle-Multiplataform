/* j2c v4: Video_anon3_anon1 */
#include "j2c_all.h"

void Video_anon3_anon1___init(Video_anon3_anon1 *self) {
    if (!self) return;
}

Video_anon3_anon1 *Video_anon3_anon1_new(Video_anon3 *j2c_outer) {
    Video_anon3_anon1 *self = (Video_anon3_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(Video_anon3_anon1));
    if (!self) return NULL;
    self->__cls = Video_anon3_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    Video_anon3_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void Video_anon3_anon1_run(Video_anon3_anon1 *self) {
    Dialog_dismiss(self->j2c_outer->dialog);
    (Video_dialogshow = false);
    (SoundEffect_BGSE = "");
    (SoundEffect_SEBG = (-1));
}

