/* j2c v4: Screen_anon11 */
#include "j2c_all.h"

void Screen_anon11___init(Screen_anon11 *self) {
    if (!self) return;
}

Screen_anon11 *Screen_anon11_new(Screen *j2c_outer, bool j2c_cap_animate, int32_t j2c_cap_mine) {
    Screen_anon11 *self = (Screen_anon11 *)J2C_OBJECT_CALLOC(1, sizeof(Screen_anon11));
    if (!self) return NULL;
    self->__cls = Screen_anon11_CLSID;
    self->j2c_outer = j2c_outer;
    self->animate = j2c_cap_animate;
    self->mine = j2c_cap_mine;
    Screen_anon11___init(self);
    return self;
}

/* parcial: 1 TODO */
void Screen_anon11_onLoaded(Screen_anon11 *self, File * file, Bitmap * bmp) {
    if (((self->mine == self->j2c_outer->token) && (!self->j2c_outer->done))) {
        Backdrop_show(self->j2c_outer->backdrop, BitmapDrawable_newResources(J2C_TODO("API externa sem esse metodo", "Context.getResources"), bmp), self->animate);
    }
}

