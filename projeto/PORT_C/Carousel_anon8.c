/* j2c v4: Carousel_anon8 */
#include "j2c_all.h"

void Carousel_anon8___init(Carousel_anon8 *self) {
    if (!self) return;
}

Carousel_anon8 *Carousel_anon8_new(Carousel *j2c_outer, bool j2c_cap_animate, int32_t j2c_cap_mine) {
    Carousel_anon8 *self = (Carousel_anon8 *)J2C_OBJECT_CALLOC(1, sizeof(Carousel_anon8));
    if (!self) return NULL;
    self->__cls = Carousel_anon8_CLSID;
    self->j2c_outer = j2c_outer;
    self->animate = j2c_cap_animate;
    self->mine = j2c_cap_mine;
    Carousel_anon8___init(self);
    return self;
}

/* parcial: 1 TODO */
void Carousel_anon8_onLoaded(Carousel_anon8 *self, File * file, Bitmap * bmp) {
    if (((self->mine == self->j2c_outer->token) && (!self->j2c_outer->done))) {
        {
        Backdrop_show(self->j2c_outer->backdrop, BitmapDrawable_newResources(J2C_TODO("API externa sem esse metodo", "Context.getResources"), bmp), self->animate);
        }
    }
}

