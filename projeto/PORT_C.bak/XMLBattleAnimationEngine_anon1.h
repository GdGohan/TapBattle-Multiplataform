/* j2c v4: XMLBattleAnimationEngine_anon1 (de XMLBattleAnimationEngine.java) */
#ifndef J2C_XMLBATTLEANIMATIONENGINE_ANON1_H
#define J2C_XMLBATTLEANIMATIONENGINE_ANON1_H

typedef struct XMLBattleAnimationEngine_anon1 {
    int32_t __cls;
    Context * context;
    int32_t cpuIndex;
    Handler * handler;
    int32_t playerIndex;
    const char * xmlPath;
} XMLBattleAnimationEngine_anon1;


void XMLBattleAnimationEngine_anon1___init(XMLBattleAnimationEngine_anon1 *self);
XMLBattleAnimationEngine_anon1 *XMLBattleAnimationEngine_anon1_new(Context * j2c_cap_context, int32_t j2c_cap_cpuIndex, Handler * j2c_cap_handler, int32_t j2c_cap_playerIndex, const char * j2c_cap_xmlPath);
void XMLBattleAnimationEngine_anon1_run(XMLBattleAnimationEngine_anon1 *self);
#endif
