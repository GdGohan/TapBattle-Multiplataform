/* j2c v4: XMLBattleAnimationEngine_anon2 (de XMLBattleAnimationEngine.java) */
#ifndef J2C_XMLBATTLEANIMATIONENGINE_ANON2_H
#define J2C_XMLBATTLEANIMATIONENGINE_ANON2_H

typedef struct XMLBattleAnimationEngine_anon2 {
    int32_t __cls;
    Context * context;
    int32_t cpuIndex;
    AnimEvent * e;
    int32_t playerIndex;
} XMLBattleAnimationEngine_anon2;


void XMLBattleAnimationEngine_anon2___init(XMLBattleAnimationEngine_anon2 *self);
XMLBattleAnimationEngine_anon2 *XMLBattleAnimationEngine_anon2_new(Context * j2c_cap_context, int32_t j2c_cap_cpuIndex, AnimEvent * j2c_cap_e, int32_t j2c_cap_playerIndex);
void XMLBattleAnimationEngine_anon2_run(XMLBattleAnimationEngine_anon2 *self);
#endif
