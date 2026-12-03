/* j2c v4: Carousel_anon6 */
#include "j2c_all.h"

void Carousel_anon6___init(Carousel_anon6 *self) {
    if (!self) return;
}

Carousel_anon6 *Carousel_anon6_new(Carousel *j2c_outer) {
    Carousel_anon6 *self = (Carousel_anon6 *)J2C_OBJECT_CALLOC(1, sizeof(Carousel_anon6));
    if (!self) return NULL;
    self->__cls = Carousel_anon6_CLSID;
    self->j2c_outer = j2c_outer;
    Carousel_anon6___init(self);
    return self;
}

/* completo: 0 TODO */
bool Carousel_anon6_onDown(Carousel_anon6 *self, MotionEvent * e) {
    return true;
}

/* completo: 0 TODO */
bool Carousel_anon6_onFling(Carousel_anon6 *self, MotionEvent * a, MotionEvent * b, float vx, float vy) {
    if (((fabsf(vx) > 600) && (fabsf(vx) > (fabsf(vy) * 1.5f)))) {
        {
        Carousel_go(self->j2c_outer, ((vx < 0) ? 1 : (-1)));
        return true;
        }
    }
    return false;
}

