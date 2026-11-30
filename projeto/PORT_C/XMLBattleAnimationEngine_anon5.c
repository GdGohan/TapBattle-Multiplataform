/* j2c v4: XMLBattleAnimationEngine_anon5 */
#include "j2c_all.h"

void XMLBattleAnimationEngine_anon5___init(XMLBattleAnimationEngine_anon5 *self) {
    if (!self) return;
}

XMLBattleAnimationEngine_anon5 *XMLBattleAnimationEngine_anon5_new(void) {
    XMLBattleAnimationEngine_anon5 *self = (XMLBattleAnimationEngine_anon5 *)J2C_OBJECT_CALLOC(1, sizeof(XMLBattleAnimationEngine_anon5));
    if (!self) return NULL;
    self->__cls = XMLBattleAnimationEngine_anon5_CLSID;
    self->wasPlaying = false;
    XMLBattleAnimationEngine_anon5___init(self);
    return self;
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_anon5_onStartTrackingTouch(XMLBattleAnimationEngine_anon5 *self, SeekBar * seekBar) {
    (self->wasPlaying = XMLBattleAnimationEngine_animationShow);
    (XMLBattleAnimationEngine_animationShow = false);
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_anon5_onProgressChanged(XMLBattleAnimationEngine_anon5 *self, SeekBar * seekBar, int32_t progress, bool fromUser) {
    if (fromUser) {
        {
        XMLBattleAnimationEngine_seekAnimationTo(progress);
        }
    }
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_anon5_onStopTrackingTouch(XMLBattleAnimationEngine_anon5 *self, SeekBar * seekBar) {
    (XMLBattleAnimationEngine_animationShow = self->wasPlaying);
}

