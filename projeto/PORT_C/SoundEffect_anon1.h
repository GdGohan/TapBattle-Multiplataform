/* j2c v4: SoundEffect_anon1 (de SoundEffect.java) */
#ifndef J2C_SOUNDEFFECT_ANON1_H
#define J2C_SOUNDEFFECT_ANON1_H

typedef struct SoundEffect_anon1 {
    int32_t __cls;
    SoundEffect *j2c_outer;
    File * file;
    float volume;
} SoundEffect_anon1;


void SoundEffect_anon1___init(SoundEffect_anon1 *self);
SoundEffect_anon1 *SoundEffect_anon1_new(SoundEffect *j2c_outer, File * j2c_cap_file, float j2c_cap_volume);
void SoundEffect_anon1_run(SoundEffect_anon1 *self);
#endif
