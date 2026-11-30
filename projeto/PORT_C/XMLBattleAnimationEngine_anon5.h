/* j2c v4: XMLBattleAnimationEngine_anon5 (de XMLBattleAnimationEngine.java) */
#ifndef J2C_XMLBATTLEANIMATIONENGINE_ANON5_H
#define J2C_XMLBATTLEANIMATIONENGINE_ANON5_H

typedef struct XMLBattleAnimationEngine_anon5 {
    int32_t __cls;
    bool wasPlaying;
} XMLBattleAnimationEngine_anon5;


void XMLBattleAnimationEngine_anon5___init(XMLBattleAnimationEngine_anon5 *self);
XMLBattleAnimationEngine_anon5 *XMLBattleAnimationEngine_anon5_new(void);
void XMLBattleAnimationEngine_anon5_onStartTrackingTouch(XMLBattleAnimationEngine_anon5 *self, SeekBar * seekBar);
void XMLBattleAnimationEngine_anon5_onProgressChanged(XMLBattleAnimationEngine_anon5 *self, SeekBar * seekBar, int32_t progress, bool fromUser);
void XMLBattleAnimationEngine_anon5_onStopTrackingTouch(XMLBattleAnimationEngine_anon5 *self, SeekBar * seekBar);
#endif
