/* j2c v4: XMLBattleAnimationEngine_anon8 */
#include "j2c_all.h"

void XMLBattleAnimationEngine_anon8___init(XMLBattleAnimationEngine_anon8 *self) {
    if (!self) return;
}

XMLBattleAnimationEngine_anon8 *XMLBattleAnimationEngine_anon8_new(int32_t j2c_cap_i) {
    XMLBattleAnimationEngine_anon8 *self = (XMLBattleAnimationEngine_anon8 *)J2C_OBJECT_CALLOC(1, sizeof(XMLBattleAnimationEngine_anon8));
    if (!self) return NULL;
    self->__cls = XMLBattleAnimationEngine_anon8_CLSID;
    self->i = j2c_cap_i;
    XMLBattleAnimationEngine_anon8___init(self);
    return self;
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_anon8_run(XMLBattleAnimationEngine_anon8 *self) {
    XMLBattleAnimationEngine_playSE(Utility_activ, self->i);
}

