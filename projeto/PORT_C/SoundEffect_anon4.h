/* j2c v4: SoundEffect_anon4 (de SoundEffect.java) */
#ifndef J2C_SOUNDEFFECT_ANON4_H
#define J2C_SOUNDEFFECT_ANON4_H

typedef struct SoundEffect_anon4 {
    int32_t __cls;
    SoundEffect *j2c_outer;
    Context * context;
    float f;
    bool resume;
    const char * str2;
    bool z;
} SoundEffect_anon4;


void SoundEffect_anon4___init(SoundEffect_anon4 *self);
SoundEffect_anon4 *SoundEffect_anon4_new(SoundEffect *j2c_outer, Context * j2c_cap_context, float j2c_cap_f, bool j2c_cap_resume, const char * j2c_cap_str2, bool j2c_cap_z);
void SoundEffect_anon4_run(SoundEffect_anon4 *self);
#endif
