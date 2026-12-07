/* j2c v4: Carousel_anon5 */
#include "j2c_all.h"

void Carousel_anon5___init(Carousel_anon5 *self) {
    if (!self) return;
}

Carousel_anon5 *Carousel_anon5_new(Carousel *j2c_outer) {
    Carousel_anon5 *self = (Carousel_anon5 *)J2C_OBJECT_CALLOC(1, sizeof(Carousel_anon5));
    if (!self) return NULL;
    self->__cls = Carousel_anon5_CLSID;
    self->j2c_outer = j2c_outer;
    Carousel_anon5___init(self);
    return self;
}

/* completo: 0 TODO */
void Carousel_anon5_run(Carousel_anon5 *self) {
    Carousel_choose(self->j2c_outer);
}

