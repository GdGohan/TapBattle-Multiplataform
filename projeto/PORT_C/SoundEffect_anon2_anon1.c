/* j2c v4: SoundEffect_anon2_anon1 */
#include "j2c_all.h"

void SoundEffect_anon2_anon1___init(SoundEffect_anon2_anon1 *self) {
    if (!self) return;
}

SoundEffect_anon2_anon1 *SoundEffect_anon2_anon1_new(SoundEffect_anon2 *j2c_outer) {
    SoundEffect_anon2_anon1 *self = (SoundEffect_anon2_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(SoundEffect_anon2_anon1));
    if (!self) return NULL;
    self->__cls = SoundEffect_anon2_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    SoundEffect_anon2_anon1___init(self);
    return self;
}

/* parcial: 5 TODO */
void SoundEffect_anon2_anon1_run(SoundEffect_anon2_anon1 *self) {
    if (((J2C_TODO("campo inexistente", "SoundEffect_anon2_anon1.mp") != NULL) && (!J2C_TODO("metodo de objeto sem tipo", "isPlaying")))) {
        {
        J2C_TODO("metodo de objeto sem tipo", "start");
        }
    }
}

