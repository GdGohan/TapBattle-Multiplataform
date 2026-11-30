/* j2c v4: SoundEffect_anon1_anon1 */
#include "j2c_all.h"

void SoundEffect_anon1_anon1___init(SoundEffect_anon1_anon1 *self) {
    if (!self) return;
}

SoundEffect_anon1_anon1 *SoundEffect_anon1_anon1_new(SoundEffect_anon1 *j2c_outer) {
    SoundEffect_anon1_anon1 *self = (SoundEffect_anon1_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(SoundEffect_anon1_anon1));
    if (!self) return NULL;
    self->__cls = SoundEffect_anon1_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    SoundEffect_anon1_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void SoundEffect_anon1_anon1_onCompletion(SoundEffect_anon1_anon1 *self, MediaPlayer * p) {
    MediaPlayer_release(p);
}

