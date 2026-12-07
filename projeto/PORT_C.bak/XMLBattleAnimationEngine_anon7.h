/* j2c v4: XMLBattleAnimationEngine_anon7 (de XMLBattleAnimationEngine.java) */
#ifndef J2C_XMLBATTLEANIMATIONENGINE_ANON7_H
#define J2C_XMLBATTLEANIMATIONENGINE_ANON7_H

typedef struct XMLBattleAnimationEngine_anon7 {
    int32_t __cls;
    int32_t duration;
    Handler * mainHandler;
} XMLBattleAnimationEngine_anon7;


void XMLBattleAnimationEngine_anon7___init(XMLBattleAnimationEngine_anon7 *self);
XMLBattleAnimationEngine_anon7 *XMLBattleAnimationEngine_anon7_new(int32_t j2c_cap_duration, Handler * j2c_cap_mainHandler);
void XMLBattleAnimationEngine_anon7_run(XMLBattleAnimationEngine_anon7 *self);
#endif
