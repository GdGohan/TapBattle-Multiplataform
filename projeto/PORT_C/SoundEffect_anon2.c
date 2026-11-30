/* j2c v4: SoundEffect_anon2 */
#include "j2c_all.h"

void SoundEffect_anon2___init(SoundEffect_anon2 *self) {
    if (!self) return;
}

SoundEffect_anon2 *SoundEffect_anon2_new(SoundEffect *j2c_outer, Handler * j2c_cap_handler, int32_t j2c_cap_i) {
    SoundEffect_anon2 *self = (SoundEffect_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(SoundEffect_anon2));
    if (!self) return NULL;
    self->__cls = SoundEffect_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    self->handler = j2c_cap_handler;
    self->i = j2c_cap_i;
    SoundEffect_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void SoundEffect_anon2_run(SoundEffect_anon2 *self) {
    Handler_postDelayed(self->handler, (Runnable)SoundEffect_anon2_anon1_run, SoundEffect_anon2_anon1_new(self), (int64_t)((((int64_t)(self->i)) * 1000)));
}

