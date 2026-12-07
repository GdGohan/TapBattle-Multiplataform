/* j2c v4: Carousel_anon2 */
#include "j2c_all.h"

void Carousel_anon2___init(Carousel_anon2 *self) {
    if (!self) return;
}

Carousel_anon2 *Carousel_anon2_new(Carousel *j2c_outer) {
    Carousel_anon2 *self = (Carousel_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(Carousel_anon2));
    if (!self) return NULL;
    self->__cls = Carousel_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    Carousel_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void Carousel_anon2_run(Carousel_anon2 *self) {
    Carousel_cancel(self->j2c_outer);
}

