/* j2c v4: XMLBattleAnimationEngine_anon1 */
#include "j2c_all.h"

void XMLBattleAnimationEngine_anon1___init(XMLBattleAnimationEngine_anon1 *self) {
    if (!self) return;
}

XMLBattleAnimationEngine_anon1 *XMLBattleAnimationEngine_anon1_new(Context * j2c_cap_context, int32_t j2c_cap_cpuIndex, Handler * j2c_cap_handler, int32_t j2c_cap_playerIndex, const char * j2c_cap_xmlPath) {
    XMLBattleAnimationEngine_anon1 *self = (XMLBattleAnimationEngine_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(XMLBattleAnimationEngine_anon1));
    if (!self) return NULL;
    self->__cls = XMLBattleAnimationEngine_anon1_CLSID;
    self->context = j2c_cap_context;
    self->cpuIndex = j2c_cap_cpuIndex;
    self->handler = j2c_cap_handler;
    self->playerIndex = j2c_cap_playerIndex;
    self->xmlPath = J2C_strkeep(j2c_cap_xmlPath);
    XMLBattleAnimationEngine_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_anon1_run(XMLBattleAnimationEngine_anon1 *self) {
    Handler_post(self->handler, (Runnable)XMLBattleAnimationEngine_anon1_anon1_run, XMLBattleAnimationEngine_anon1_anon1_new(self));
}

