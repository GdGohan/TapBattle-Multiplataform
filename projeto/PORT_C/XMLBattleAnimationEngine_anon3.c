/* j2c v4: XMLBattleAnimationEngine_anon3 */
#include "j2c_all.h"

void XMLBattleAnimationEngine_anon3___init(XMLBattleAnimationEngine_anon3 *self) {
    if (!self) return;
}

XMLBattleAnimationEngine_anon3 *XMLBattleAnimationEngine_anon3_new(void) {
    XMLBattleAnimationEngine_anon3 *self = (XMLBattleAnimationEngine_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(XMLBattleAnimationEngine_anon3));
    if (!self) return NULL;
    self->__cls = XMLBattleAnimationEngine_anon3_CLSID;
    XMLBattleAnimationEngine_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_anon3_onClick(XMLBattleAnimationEngine_anon3 *self, View * v) {
    if (((XMLBattleAnimationEngine_dialog != NULL) && Dialog_isShowing(XMLBattleAnimationEngine_dialog))) {
        {
        Dialog_dismiss(XMLBattleAnimationEngine_dialog);
        }
    }
    (XMLBattleAnimationEngine_animationShow = false);
    (XMLBattleAnimationEngine_animationDialogShow = false);
    (XMLBattleAnimationEngine_pausegm = false);
    (XMLBattleAnimationEngine_blocktouch = false);
    Handler_removeCallbacksAndMessages(XMLBattleAnimationEngine_animationHandler, NULL);
}

