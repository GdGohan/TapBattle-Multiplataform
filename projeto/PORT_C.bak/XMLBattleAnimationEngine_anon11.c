/* j2c v4: XMLBattleAnimationEngine_anon11 */
#include "j2c_all.h"

void XMLBattleAnimationEngine_anon11___init(XMLBattleAnimationEngine_anon11 *self) {
    if (!self) return;
}

XMLBattleAnimationEngine_anon11 *XMLBattleAnimationEngine_anon11_new(VideoView * j2c_cap_vv) {
    XMLBattleAnimationEngine_anon11 *self = (XMLBattleAnimationEngine_anon11 *)J2C_OBJECT_CALLOC(1, sizeof(XMLBattleAnimationEngine_anon11));
    if (!self) return NULL;
    self->__cls = XMLBattleAnimationEngine_anon11_CLSID;
    self->vv = j2c_cap_vv;
    XMLBattleAnimationEngine_anon11___init(self);
    return self;
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_anon11_onCompletion(XMLBattleAnimationEngine_anon11 *self, MediaPlayer * mp) {
    ViewGroup_removeView(XMLBattleAnimationEngine_videoLayer, self->vv);
}

