/* j2c v4: XMLBattleAnimationEngine_anon4 */
#include "j2c_all.h"

void XMLBattleAnimationEngine_anon4___init(XMLBattleAnimationEngine_anon4 *self) {
    if (!self) return;
}

XMLBattleAnimationEngine_anon4 *XMLBattleAnimationEngine_anon4_new(SeekBar * j2c_cap_timeline) {
    XMLBattleAnimationEngine_anon4 *self = (XMLBattleAnimationEngine_anon4 *)J2C_OBJECT_CALLOC(1, sizeof(XMLBattleAnimationEngine_anon4));
    if (!self) return NULL;
    self->__cls = XMLBattleAnimationEngine_anon4_CLSID;
    self->timeline = j2c_cap_timeline;
    XMLBattleAnimationEngine_anon4___init(self);
    return self;
}

/* parcial: 1 TODO */
void XMLBattleAnimationEngine_anon4_run(XMLBattleAnimationEngine_anon4 *self) {
    if (XMLBattleAnimationEngine_animationShow) {
        {
        int32_t pos = XMLBattleAnimationEngine_getCurrentAnimationPosition();
        J2C_TODO("API externa sem esse metodo", "SeekBar.setProgress");
        Handler_postDelayed(XMLBattleAnimationEngine_animationHandler, (Runnable)XMLBattleAnimationEngine_anon4_run, self, (int64_t)(30));
        }
    }
}

