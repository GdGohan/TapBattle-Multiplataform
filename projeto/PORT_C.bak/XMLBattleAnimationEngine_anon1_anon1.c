/* j2c v4: XMLBattleAnimationEngine_anon1_anon1 */
#include "j2c_all.h"

void XMLBattleAnimationEngine_anon1_anon1___init(XMLBattleAnimationEngine_anon1_anon1 *self) {
    if (!self) return;
}

XMLBattleAnimationEngine_anon1_anon1 *XMLBattleAnimationEngine_anon1_anon1_new(XMLBattleAnimationEngine_anon1 *j2c_outer) {
    XMLBattleAnimationEngine_anon1_anon1 *self = (XMLBattleAnimationEngine_anon1_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(XMLBattleAnimationEngine_anon1_anon1));
    if (!self) return NULL;
    self->__cls = XMLBattleAnimationEngine_anon1_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    XMLBattleAnimationEngine_anon1_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_anon1_anon1_run(XMLBattleAnimationEngine_anon1_anon1 *self) {
    XMLBattleAnimationEngine_play(self->j2c_outer->context, self->j2c_outer->xmlPath, self->j2c_outer->playerIndex, self->j2c_outer->cpuIndex, false);
}

