/* j2c v4: XMLBattleAnimationEngine_anon7_anon1 */
#include "j2c_all.h"

void XMLBattleAnimationEngine_anon7_anon1___init(XMLBattleAnimationEngine_anon7_anon1 *self) {
    if (!self) return;
}

XMLBattleAnimationEngine_anon7_anon1 *XMLBattleAnimationEngine_anon7_anon1_new(XMLBattleAnimationEngine_anon7 *j2c_outer) {
    XMLBattleAnimationEngine_anon7_anon1 *self = (XMLBattleAnimationEngine_anon7_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(XMLBattleAnimationEngine_anon7_anon1));
    if (!self) return NULL;
    self->__cls = XMLBattleAnimationEngine_anon7_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    XMLBattleAnimationEngine_anon7_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_anon7_anon1_run(XMLBattleAnimationEngine_anon7_anon1 *self) {
    if (((XMLBattleAnimationEngine_dialog != NULL) && Dialog_isShowing(XMLBattleAnimationEngine_dialog))) {
        {
        Dialog_dismiss(XMLBattleAnimationEngine_dialog);
        }
    }
    (XMLBattleAnimationEngine_animationShow = false);
    (XMLBattleAnimationEngine_pausegm = false);
    (XMLBattleAnimationEngine_blocktouch = false);
    (XMLBattleAnimationEngine_animationDialogShow = false);
}

