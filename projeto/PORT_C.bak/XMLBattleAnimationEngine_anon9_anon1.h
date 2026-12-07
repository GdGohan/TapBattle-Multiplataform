/* j2c v4: XMLBattleAnimationEngine_anon9_anon1 (de XMLBattleAnimationEngine.java) */
#ifndef J2C_XMLBATTLEANIMATIONENGINE_ANON9_ANON1_H
#define J2C_XMLBATTLEANIMATIONENGINE_ANON9_ANON1_H

typedef struct XMLBattleAnimationEngine_anon9_anon1 {
    int32_t __cls;
    XMLBattleAnimationEngine_anon9 *j2c_outer;
    float endX;
    float endY;
} XMLBattleAnimationEngine_anon9_anon1;


void XMLBattleAnimationEngine_anon9_anon1___init(XMLBattleAnimationEngine_anon9_anon1 *self);
XMLBattleAnimationEngine_anon9_anon1 *XMLBattleAnimationEngine_anon9_anon1_new(XMLBattleAnimationEngine_anon9 *j2c_outer, float j2c_cap_endX, float j2c_cap_endY);
void XMLBattleAnimationEngine_anon9_anon1_onAnimationStart(XMLBattleAnimationEngine_anon9_anon1 *self, Animation * animation);
void XMLBattleAnimationEngine_anon9_anon1_onAnimationEnd(XMLBattleAnimationEngine_anon9_anon1 *self, Animation * animation);
void XMLBattleAnimationEngine_anon9_anon1_onAnimationRepeat(XMLBattleAnimationEngine_anon9_anon1 *self, Animation * animation);
#endif
