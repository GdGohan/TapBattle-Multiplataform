/* j2c v4: Carousel_anon1 */
#include "j2c_all.h"

void Carousel_anon1___init(Carousel_anon1 *self) {
    if (!self) return;
}

Carousel_anon1 *Carousel_anon1_new(Carousel *j2c_outer) {
    Carousel_anon1 *self = (Carousel_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(Carousel_anon1));
    if (!self) return NULL;
    self->__cls = Carousel_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    Carousel_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void Carousel_anon1_onLeft(Carousel_anon1 *self) {
    Carousel_go(self->j2c_outer, (-1));
}

/* completo: 0 TODO */
void Carousel_anon1_onRight(Carousel_anon1 *self) {
    Carousel_go(self->j2c_outer, 1);
}

/* completo: 0 TODO */
void Carousel_anon1_onConfirm(Carousel_anon1 *self) {
    Carousel_choose(self->j2c_outer);
}

/* completo: 0 TODO */
void Carousel_anon1_onCancel(Carousel_anon1 *self) {
    Carousel_cancel(self->j2c_outer);
}

