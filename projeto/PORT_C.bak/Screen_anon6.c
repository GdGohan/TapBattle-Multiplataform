/* j2c v4: Screen_anon6 */
#include "j2c_all.h"

void Screen_anon6___init(Screen_anon6 *self) {
    if (!self) return;
}

Screen_anon6 *Screen_anon6_new(Screen *j2c_outer) {
    Screen_anon6 *self = (Screen_anon6 *)J2C_OBJECT_CALLOC(1, sizeof(Screen_anon6));
    if (!self) return NULL;
    self->__cls = Screen_anon6_CLSID;
    self->j2c_outer = j2c_outer;
    Screen_anon6___init(self);
    return self;
}

/* completo: 0 TODO */
void Screen_anon6_run(Screen_anon6 *self) {
    Screen_shiftGallery(self->j2c_outer, 1);
}

