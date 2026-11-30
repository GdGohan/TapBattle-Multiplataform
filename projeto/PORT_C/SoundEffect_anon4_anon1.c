/* j2c v4: SoundEffect_anon4_anon1 */
#include "j2c_all.h"

void SoundEffect_anon4_anon1___init(SoundEffect_anon4_anon1 *self) {
    if (!self) return;
}

SoundEffect_anon4_anon1 *SoundEffect_anon4_anon1_new(SoundEffect_anon4 *j2c_outer) {
    SoundEffect_anon4_anon1 *self = (SoundEffect_anon4_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(SoundEffect_anon4_anon1));
    if (!self) return NULL;
    self->__cls = SoundEffect_anon4_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    SoundEffect_anon4_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void SoundEffect_anon4_anon1_onChosen(SoundEffect_anon4_anon1 *self, const char * bgmFile) {
    if (Str_eq(bgmFile, self->j2c_outer->str2)) {
        {
        if (self->j2c_outer->resume) {
            SoundEffect_resumeCurrentBgm(self->j2c_outer->j2c_outer);
        }
        }
    } else {
        {
        SoundEffect_playBgm2(self->j2c_outer->j2c_outer, self->j2c_outer->context, bgmFile, self->j2c_outer->f, self->j2c_outer->z);
        }
    }
}

/* completo: 0 TODO */
void SoundEffect_anon4_anon1_onCancel(SoundEffect_anon4_anon1 *self) {
    if (self->j2c_outer->resume) {
        SoundEffect_resumeCurrentBgm(self->j2c_outer->j2c_outer);
    }
}

/* parcial: 3 TODO */
void SoundEffect_anon4_anon1_onClosed(SoundEffect_anon4_anon1 *self) {
    (J2C_TODO("campo desconhecido", "mshow") = false);
    J2C_TODO("metodo de objeto sem tipo", "notifyAll");
}

