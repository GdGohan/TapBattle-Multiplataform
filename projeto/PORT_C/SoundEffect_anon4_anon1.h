/* j2c v4: SoundEffect_anon4_anon1 (de SoundEffect.java) */
#ifndef J2C_SOUNDEFFECT_ANON4_ANON1_H
#define J2C_SOUNDEFFECT_ANON4_ANON1_H

typedef struct SoundEffect_anon4_anon1 {
    int32_t __cls;
    SoundEffect_anon4 *j2c_outer;
} SoundEffect_anon4_anon1;


void SoundEffect_anon4_anon1___init(SoundEffect_anon4_anon1 *self);
SoundEffect_anon4_anon1 *SoundEffect_anon4_anon1_new(SoundEffect_anon4 *j2c_outer);
void SoundEffect_anon4_anon1_onChosen(SoundEffect_anon4_anon1 *self, const char * bgmFile);
void SoundEffect_anon4_anon1_onCancel(SoundEffect_anon4_anon1 *self);
void SoundEffect_anon4_anon1_onClosed(SoundEffect_anon4_anon1 *self);
#endif
