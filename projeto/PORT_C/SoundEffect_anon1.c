/* j2c v4: SoundEffect_anon1 */
#include "j2c_all.h"

void SoundEffect_anon1___init(SoundEffect_anon1 *self) {
    if (!self) return;
}

SoundEffect_anon1 *SoundEffect_anon1_new(SoundEffect *j2c_outer, File * j2c_cap_file, float j2c_cap_volume) {
    SoundEffect_anon1 *self = (SoundEffect_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(SoundEffect_anon1));
    if (!self) return NULL;
    self->__cls = SoundEffect_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    self->file = j2c_cap_file;
    self->volume = j2c_cap_volume;
    SoundEffect_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void SoundEffect_anon1_run(SoundEffect_anon1 *self) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            MediaPlayer * mp = MediaPlayer_new();
            MediaPlayer_setDataSource(mp, File_getAbsolutePath(self->file));
            MediaPlayer_setVolume(mp, self->volume, self->volume);
            MediaPlayer_setOnCompletionListener(mp, (MediaPlayer_Listener)j2c_tramp_MediaPlayer_Listener_onCompletion_1, (void *)(SoundEffect_anon1_anon1_new(self)));
            MediaPlayer_prepare(mp);
            MediaPlayer_start(mp);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
            }
        }
    }
}

