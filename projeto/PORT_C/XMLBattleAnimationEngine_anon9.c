/* j2c v4: XMLBattleAnimationEngine_anon9 */
#include "j2c_all.h"

void XMLBattleAnimationEngine_anon9___init(XMLBattleAnimationEngine_anon9 *self) {
    if (!self) return;
}

XMLBattleAnimationEngine_anon9 *XMLBattleAnimationEngine_anon9_new(AnimEvent * j2c_cap_e, ImageView * j2c_cap_iv, const char * j2c_cap_key, FrameLayout * j2c_cap_layer, RotateAnimation * j2c_cap_rotateAnim) {
    XMLBattleAnimationEngine_anon9 *self = (XMLBattleAnimationEngine_anon9 *)J2C_OBJECT_CALLOC(1, sizeof(XMLBattleAnimationEngine_anon9));
    if (!self) return NULL;
    self->__cls = XMLBattleAnimationEngine_anon9_CLSID;
    self->e = j2c_cap_e;
    self->iv = j2c_cap_iv;
    self->key = J2C_strkeep(j2c_cap_key);
    self->layer = j2c_cap_layer;
    self->rotateAnim = j2c_cap_rotateAnim;
    XMLBattleAnimationEngine_anon9___init(self);
    return self;
}

/* parcial: 2 TODO */
void XMLBattleAnimationEngine_anon9_run(XMLBattleAnimationEngine_anon9 *self) {
    float refWidth = XMLBattleAnimationEngine_baseWidth;
    float refHeight = XMLBattleAnimationEngine_baseHeight;
    float logicalStartX = (refWidth * self->e->x);
    float logicalStartY = (refHeight * self->e->y);
    float logicalEndX = (refWidth * self->e->moveToX);
    float logicalEndY = (refHeight * self->e->moveToY);
    float startX = ((XMLBattleAnimationEngine_offsetX + (logicalStartX * XMLBattleAnimationEngine_scaleXFactor)) - (View_getWidthWithUnused(self->iv, NULL) / 2.0f));
    float startY = ((XMLBattleAnimationEngine_offsetY + (logicalStartY * XMLBattleAnimationEngine_scaleYFactor)) - (j2c_virt_getHeight_0((void *)(self->iv)) / 2.0f));
    float endX = ((XMLBattleAnimationEngine_offsetX + (logicalEndX * XMLBattleAnimationEngine_scaleXFactor)) - (View_getWidthWithUnused(self->iv, NULL) / 2.0f));
    float endY = ((XMLBattleAnimationEngine_offsetY + (logicalEndY * XMLBattleAnimationEngine_scaleYFactor)) - (j2c_virt_getHeight_0((void *)(self->iv)) / 2.0f));
    View_setX(self->iv, startX);
    j2c_virt_setY_1((void *)(self->iv), startY);
    View_setVisibility(self->iv, 0);
    if ((XMLBattleAnimationEngine_exclusiveFrames && (!self->e->keep))) {
        {
        ImageView * prev = J2CMap_put(XMLBattleAnimationEngine_lastView, ((const void *)(J2C_strkeep(self->key))), (void *)(self->iv));
        if ((((prev != NULL) && (prev != self->iv)) && (View_getParent(prev) == self->layer))) {
            {
            View_clearAnimation(prev);
            ViewGroup_removeView(self->layer, prev);
            }
        }
        }
    }
    TranslateAnimation * translate = TranslateAnimation_new(0, (endX - startX), 0, (endY - startY));
    Animation_setDuration(translate, self->e->duration);
    Animation_setFillAfter(translate, self->e->keep);
    Animation_setInterpolator(translate, XMLBattleAnimationEngine_getLegacyInterpolator(self->e->interpolator));
    AlphaAnimation * alpha = AlphaAnimation_new(J2C_TODO("API externa sem esse metodo", "ImageView.getAlpha"), self->e->alpha);
    Animation_setDuration(alpha, self->e->duration);
    Animation_setFillAfter(alpha, self->e->keep);
    Animation_setInterpolator(alpha, XMLBattleAnimationEngine_getLegacyInterpolator(self->e->interpolator));
    AnimationSet * set = AnimationSet_new(true);
    Animation_addAnimation(set, translate);
    Animation_addAnimation(set, alpha);
    Animation_addAnimation(set, self->rotateAnim);
    Animation_setAnimationListener(set, XMLBattleAnimationEngine_anon9_anon1_new(self, endX, endY), NULL);
    J2C_TODO("API externa sem esse metodo", "ImageView.startAnimation");
}

