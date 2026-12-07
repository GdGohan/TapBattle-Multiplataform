/* j2c v4: XMLBattleAnimationEngine_anon2 */
#include "j2c_all.h"

void XMLBattleAnimationEngine_anon2___init(XMLBattleAnimationEngine_anon2 *self) {
    if (!self) return;
}

XMLBattleAnimationEngine_anon2 *XMLBattleAnimationEngine_anon2_new(Context * j2c_cap_context, int32_t j2c_cap_cpuIndex, AnimEvent * j2c_cap_e, int32_t j2c_cap_playerIndex) {
    XMLBattleAnimationEngine_anon2 *self = (XMLBattleAnimationEngine_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(XMLBattleAnimationEngine_anon2));
    if (!self) return NULL;
    self->__cls = XMLBattleAnimationEngine_anon2_CLSID;
    self->context = j2c_cap_context;
    self->cpuIndex = j2c_cap_cpuIndex;
    self->e = j2c_cap_e;
    self->playerIndex = j2c_cap_playerIndex;
    XMLBattleAnimationEngine_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_anon2_run(XMLBattleAnimationEngine_anon2 *self) {
    XMLBattleAnimationEngine_execute(self->context, self->e, self->playerIndex, self->cpuIndex);
}

