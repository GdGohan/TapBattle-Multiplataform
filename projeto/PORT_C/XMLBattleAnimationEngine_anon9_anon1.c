/* j2c v4: XMLBattleAnimationEngine_anon9_anon1 */
#include "j2c_all.h"

void XMLBattleAnimationEngine_anon9_anon1___init(XMLBattleAnimationEngine_anon9_anon1 *self) {
    if (!self) return;
}

XMLBattleAnimationEngine_anon9_anon1 *XMLBattleAnimationEngine_anon9_anon1_new(XMLBattleAnimationEngine_anon9 *j2c_outer, float j2c_cap_endX, float j2c_cap_endY) {
    XMLBattleAnimationEngine_anon9_anon1 *self = (XMLBattleAnimationEngine_anon9_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(XMLBattleAnimationEngine_anon9_anon1));
    if (!self) return NULL;
    self->__cls = XMLBattleAnimationEngine_anon9_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    self->endX = j2c_cap_endX;
    self->endY = j2c_cap_endY;
    XMLBattleAnimationEngine_anon9_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_anon9_anon1_onAnimationStart(XMLBattleAnimationEngine_anon9_anon1 *self, Animation * animation) {
}

/* parcial: 1 TODO */
void XMLBattleAnimationEngine_anon9_anon1_onAnimationEnd(XMLBattleAnimationEngine_anon9_anon1 *self, Animation * animation) {
    if ((!self->j2c_outer->e->keep)) {
        {
        if ((J2C_TODO("campo desconhecido", "exclusiveFrames") && Str_eq("frame", self->j2c_outer->e->type))) {
            {
            View_postDelayed(self->j2c_outer->iv, (Task)j2c_tramp_Task_run_0, (void *)(XMLBattleAnimationEngine_anon9_anon1_anon1_new(self)), 150);
            }
        } else {
            {
            ViewGroup_removeView(self->j2c_outer->layer, self->j2c_outer->iv);
            }
        }
        }
    } else {
        {
        View_clearAnimation(self->j2c_outer->iv);
        View_setX(self->j2c_outer->iv, self->endX);
        j2c_virt_setY_1((void *)(self->j2c_outer->iv), self->endY);
        }
    }
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_anon9_anon1_onAnimationRepeat(XMLBattleAnimationEngine_anon9_anon1 *self, Animation * animation) {
}

