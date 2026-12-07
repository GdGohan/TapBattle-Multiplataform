/* j2c v4: XMLBattleAnimationEngine_anon12 */
#include "j2c_all.h"

void XMLBattleAnimationEngine_anon12___init(XMLBattleAnimationEngine_anon12 *self) {
    if (!self) return;
}

XMLBattleAnimationEngine_anon12 *XMLBattleAnimationEngine_anon12_new(void) {
    XMLBattleAnimationEngine_anon12 *self = (XMLBattleAnimationEngine_anon12 *)J2C_OBJECT_CALLOC(1, sizeof(XMLBattleAnimationEngine_anon12));
    if (!self) return NULL;
    self->__cls = XMLBattleAnimationEngine_anon12_CLSID;
    XMLBattleAnimationEngine_anon12___init(self);
    return self;
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_anon12_onCompletion(XMLBattleAnimationEngine_anon12 *self, MediaPlayer * mp) {
    MediaPlayer_release(mp);
}

