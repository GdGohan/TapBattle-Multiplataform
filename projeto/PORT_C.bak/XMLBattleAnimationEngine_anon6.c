/* j2c v4: XMLBattleAnimationEngine_anon6 */
#include "j2c_all.h"

void XMLBattleAnimationEngine_anon6___init(XMLBattleAnimationEngine_anon6 *self) {
    if (!self) return;
}

XMLBattleAnimationEngine_anon6 *XMLBattleAnimationEngine_anon6_new(AnimEvent * j2c_cap_e) {
    XMLBattleAnimationEngine_anon6 *self = (XMLBattleAnimationEngine_anon6 *)J2C_OBJECT_CALLOC(1, sizeof(XMLBattleAnimationEngine_anon6));
    if (!self) return NULL;
    self->__cls = XMLBattleAnimationEngine_anon6_CLSID;
    self->e = j2c_cap_e;
    XMLBattleAnimationEngine_anon6___init(self);
    return self;
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_anon6_run(XMLBattleAnimationEngine_anon6 *self) {
    XMLBattleAnimationEngine_execute(Utility_activ, self->e, XMLBattleAnimationEngine_currentPlayerIndex, XMLBattleAnimationEngine_currentCpuIndex);
}

