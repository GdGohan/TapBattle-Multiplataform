/* j2c v4: EffectAnimation (de Effects.java) */
#ifndef J2C_EFFECTANIMATION_H
#define J2C_EFFECTANIMATION_H

typedef struct EffectAnimation {
    int32_t __cls;
    J2CList * frames;
    int32_t loop;
    int32_t currentFrame;
    int64_t lastFrameTime;
} EffectAnimation;


void EffectAnimation___init(EffectAnimation *self);
EffectAnimation *EffectAnimation_new(void);
#endif
