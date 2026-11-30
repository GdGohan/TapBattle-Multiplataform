/* j2c v4: XMLBattleAnimationEngine_anon7 */
#include "j2c_all.h"

void XMLBattleAnimationEngine_anon7___init(XMLBattleAnimationEngine_anon7 *self) {
    if (!self) return;
}

XMLBattleAnimationEngine_anon7 *XMLBattleAnimationEngine_anon7_new(int32_t j2c_cap_duration, Handler * j2c_cap_mainHandler) {
    XMLBattleAnimationEngine_anon7 *self = (XMLBattleAnimationEngine_anon7 *)J2C_OBJECT_CALLOC(1, sizeof(XMLBattleAnimationEngine_anon7));
    if (!self) return NULL;
    self->__cls = XMLBattleAnimationEngine_anon7_CLSID;
    self->duration = j2c_cap_duration;
    self->mainHandler = j2c_cap_mainHandler;
    XMLBattleAnimationEngine_anon7___init(self);
    return self;
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_anon7_run(XMLBattleAnimationEngine_anon7 *self) {
    Handler_postDelayed(self->mainHandler, (Runnable)XMLBattleAnimationEngine_anon7_anon1_run, XMLBattleAnimationEngine_anon7_anon1_new(self), (int64_t)(self->duration));
}

