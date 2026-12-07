/* j2c v4: SoundEffect_anon3 */
#include "j2c_all.h"

void SoundEffect_anon3___init(SoundEffect_anon3 *self) {
    if (!self) return;
}

SoundEffect_anon3 *SoundEffect_anon3_new(SoundEffect *j2c_outer, MediaPlayer * j2c_cap_mp2) {
    SoundEffect_anon3 *self = (SoundEffect_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(SoundEffect_anon3));
    if (!self) return NULL;
    self->__cls = SoundEffect_anon3_CLSID;
    self->j2c_outer = j2c_outer;
    self->mp2 = j2c_cap_mp2;
    SoundEffect_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void SoundEffect_anon3_onCompletion(SoundEffect_anon3 *self, MediaPlayer * mediaPlayer) {
    MediaPlayer_stop(self->mp2);
}

