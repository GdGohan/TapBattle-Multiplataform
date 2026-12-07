/* j2c v4: SoundEffect_anon3 (de SoundEffect.java) */
#ifndef J2C_SOUNDEFFECT_ANON3_H
#define J2C_SOUNDEFFECT_ANON3_H

typedef struct SoundEffect_anon3 {
    int32_t __cls;
    SoundEffect *j2c_outer;
    MediaPlayer * mp2;
} SoundEffect_anon3;


void SoundEffect_anon3___init(SoundEffect_anon3 *self);
SoundEffect_anon3 *SoundEffect_anon3_new(SoundEffect *j2c_outer, MediaPlayer * j2c_cap_mp2);
void SoundEffect_anon3_onCompletion(SoundEffect_anon3 *self, MediaPlayer * mediaPlayer);
#endif
