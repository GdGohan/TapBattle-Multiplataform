/* j2c v4: Carousel_anon7 */
#include "j2c_all.h"

void Carousel_anon7___init(Carousel_anon7 *self) {
    if (!self) return;
}

Carousel_anon7 *Carousel_anon7_new(Carousel *j2c_outer, GestureDetector * j2c_cap_swipe) {
    Carousel_anon7 *self = (Carousel_anon7 *)J2C_OBJECT_CALLOC(1, sizeof(Carousel_anon7));
    if (!self) return NULL;
    self->__cls = Carousel_anon7_CLSID;
    self->j2c_outer = j2c_outer;
    self->swipe = j2c_cap_swipe;
    Carousel_anon7___init(self);
    return self;
}

/* completo: 0 TODO */
bool Carousel_anon7_onTouch(Carousel_anon7 *self, View * v, MotionEvent * ev) {
    j2c_virt_onTouchEvent_1((void *)(self->swipe), ev);
    return true;
}

