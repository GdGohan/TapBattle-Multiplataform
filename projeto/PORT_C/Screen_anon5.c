/* j2c v4: Screen_anon5 */
#include "j2c_all.h"

void Screen_anon5___init(Screen_anon5 *self) {
    if (!self) return;
}

Screen_anon5 *Screen_anon5_new(Screen *j2c_outer) {
    Screen_anon5 *self = (Screen_anon5 *)J2C_OBJECT_CALLOC(1, sizeof(Screen_anon5));
    if (!self) return NULL;
    self->__cls = Screen_anon5_CLSID;
    self->j2c_outer = j2c_outer;
    Screen_anon5___init(self);
    return self;
}

/* completo: 0 TODO */
void Screen_anon5_run(Screen_anon5 *self) {
    Screen_shiftGallery(self->j2c_outer, (-1));
}

