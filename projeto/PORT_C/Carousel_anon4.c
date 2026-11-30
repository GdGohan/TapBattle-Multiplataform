/* j2c v4: Carousel_anon4 */
#include "j2c_all.h"

void Carousel_anon4___init(Carousel_anon4 *self) {
    if (!self) return;
}

Carousel_anon4 *Carousel_anon4_new(Carousel *j2c_outer) {
    Carousel_anon4 *self = (Carousel_anon4 *)J2C_OBJECT_CALLOC(1, sizeof(Carousel_anon4));
    if (!self) return NULL;
    self->__cls = Carousel_anon4_CLSID;
    self->j2c_outer = j2c_outer;
    Carousel_anon4___init(self);
    return self;
}

/* completo: 0 TODO */
void Carousel_anon4_run(Carousel_anon4 *self) {
    Carousel_go(self->j2c_outer, 1);
}

