/* j2c v4: XMLBattleAnimationEngine_anon9_anon1_anon1 */
#include "j2c_all.h"

void XMLBattleAnimationEngine_anon9_anon1_anon1___init(XMLBattleAnimationEngine_anon9_anon1_anon1 *self) {
    if (!self) return;
}

XMLBattleAnimationEngine_anon9_anon1_anon1 *XMLBattleAnimationEngine_anon9_anon1_anon1_new(XMLBattleAnimationEngine_anon9_anon1 *j2c_outer) {
    XMLBattleAnimationEngine_anon9_anon1_anon1 *self = (XMLBattleAnimationEngine_anon9_anon1_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(XMLBattleAnimationEngine_anon9_anon1_anon1));
    if (!self) return NULL;
    self->__cls = XMLBattleAnimationEngine_anon9_anon1_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    XMLBattleAnimationEngine_anon9_anon1_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_anon9_anon1_anon1_run(XMLBattleAnimationEngine_anon9_anon1_anon1 *self) {
    ViewGroup_removeView(self->j2c_outer->j2c_outer->layer, self->j2c_outer->j2c_outer->iv);
    if ((((ImageView *)(J2CMap_get(XMLBattleAnimationEngine_lastView, ((const void *)(self->j2c_outer->j2c_outer->key))))) == self->j2c_outer->j2c_outer->iv)) {
        J2CMap_remove(XMLBattleAnimationEngine_lastView, ((const void *)(self->j2c_outer->j2c_outer->key)));
    }
}

