/* j2c v4: SoundEffect_anon2 (de SoundEffect.java) */
#ifndef J2C_SOUNDEFFECT_ANON2_H
#define J2C_SOUNDEFFECT_ANON2_H

typedef struct SoundEffect_anon2 {
    int32_t __cls;
    SoundEffect *j2c_outer;
    Handler * handler;
    int32_t i;
} SoundEffect_anon2;


void SoundEffect_anon2___init(SoundEffect_anon2 *self);
SoundEffect_anon2 *SoundEffect_anon2_new(SoundEffect *j2c_outer, Handler * j2c_cap_handler, int32_t j2c_cap_i);
void SoundEffect_anon2_run(SoundEffect_anon2 *self);
#endif
