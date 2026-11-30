/* j2c v4: SpotlightView_anon1 */
#include "j2c_all.h"

void SpotlightView_anon1___init(SpotlightView_anon1 *self) {
    if (!self) return;
}

SpotlightView_anon1 *SpotlightView_anon1_new(SpotlightView *j2c_outer) {
    SpotlightView_anon1 *self = (SpotlightView_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(SpotlightView_anon1));
    if (!self) return NULL;
    self->__cls = SpotlightView_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    SpotlightView_anon1___init(self);
    return self;
}

/* parcial: 2 TODO */
void SpotlightView_anon1_onAnimationUpdate(SpotlightView_anon1 *self, ValueAnimator * a) {
    (self->j2c_outer->phase = ((float)(J2C_unboxf(((void *)(J2C_TODO("API externa sem esse metodo", "ValueAnimator.getAnimatedValue")))))));
    J2C_TODO("metodo desconhecido", "invalidate");
}

