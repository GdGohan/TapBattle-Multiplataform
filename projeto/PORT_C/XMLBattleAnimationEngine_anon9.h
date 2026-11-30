/* j2c v4: XMLBattleAnimationEngine_anon9 (de XMLBattleAnimationEngine.java) */
#ifndef J2C_XMLBATTLEANIMATIONENGINE_ANON9_H
#define J2C_XMLBATTLEANIMATIONENGINE_ANON9_H

typedef struct XMLBattleAnimationEngine_anon9 {
    int32_t __cls;
    AnimEvent * e;
    ImageView * iv;
    const char * key;
    FrameLayout * layer;
    RotateAnimation * rotateAnim;
} XMLBattleAnimationEngine_anon9;


void XMLBattleAnimationEngine_anon9___init(XMLBattleAnimationEngine_anon9 *self);
XMLBattleAnimationEngine_anon9 *XMLBattleAnimationEngine_anon9_new(AnimEvent * j2c_cap_e, ImageView * j2c_cap_iv, const char * j2c_cap_key, FrameLayout * j2c_cap_layer, RotateAnimation * j2c_cap_rotateAnim);
void XMLBattleAnimationEngine_anon9_run(XMLBattleAnimationEngine_anon9 *self);
#endif
