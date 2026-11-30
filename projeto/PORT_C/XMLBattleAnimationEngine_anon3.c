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

/* parcial: 1 TODO */
void XMLBattleAnimationEngine_anon3_onClick(XMLBattleAnimationEngine_anon3 *self, View * v) {
    if (((XMLBattleAnimationEngine_dialog != NULL) && J2C_TODO("API externa sem esse metodo", "Dialog.isShowing"))) {
        {
        j2c_virt_dismiss_0((void *)(XMLBattleAnimationEngine_dialog));
        }
    }
    (XMLBattleAnimationEngine_animationShow = false);
    (XMLBattleAnimationEngine_animationDialogShow = false);
    (XMLBattleAnimationEngine_pausegm = false);
    (XMLBattleAnimationEngine_blocktouch = false);
    Handler_removeCallbacksAndMessages(XMLBattleAnimationEngine_animationHandler, NULL);
}

