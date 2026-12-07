/* j2c v4: SoundEffect_anon4 */
#include "j2c_all.h"

void SoundEffect_anon4___init(SoundEffect_anon4 *self) {
    if (!self) return;
}

SoundEffect_anon4 *SoundEffect_anon4_new(SoundEffect *j2c_outer, Context * j2c_cap_context, float j2c_cap_f, bool j2c_cap_resume, const char * j2c_cap_str2, bool j2c_cap_z) {
    SoundEffect_anon4 *self = (SoundEffect_anon4 *)J2C_OBJECT_CALLOC(1, sizeof(SoundEffect_anon4));
    if (!self) return NULL;
    self->__cls = SoundEffect_anon4_CLSID;
    self->j2c_outer = j2c_outer;
    self->context = j2c_cap_context;
    self->f = j2c_cap_f;
    self->resume = j2c_cap_resume;
    self->str2 = J2C_strkeep(j2c_cap_str2);
    self->z = j2c_cap_z;
    SoundEffect_anon4___init(self);
    return self;
}

/* completo: 0 TODO */
void SoundEffect_anon4_run(SoundEffect_anon4 *self) {
    MusicMenu_show(self->context, self->str2, self->f, SoundEffect_anon4_anon1_new(self));
}

