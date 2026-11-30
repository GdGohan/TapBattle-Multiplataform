/* j2c v4: Carousel_anon3 */
#include "j2c_all.h"

void Carousel_anon3___init(Carousel_anon3 *self) {
    if (!self) return;
}

Carousel_anon3 *Carousel_anon3_new(Carousel *j2c_outer) {
    Carousel_anon3 *self = (Carousel_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(Carousel_anon3));
    if (!self) return NULL;
    self->__cls = Carousel_anon3_CLSID;
    self->j2c_outer = j2c_outer;
    Carousel_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void Carousel_anon3_run(Carousel_anon3 *self) {
    Carousel_go(self->j2c_outer, (-1));
}

