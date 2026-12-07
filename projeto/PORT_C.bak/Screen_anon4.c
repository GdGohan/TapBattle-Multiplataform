/* j2c v4: Screen_anon4 */
#include "j2c_all.h"

void Screen_anon4___init(Screen_anon4 *self) {
    if (!self) return;
}

Screen_anon4 *Screen_anon4_new(Screen *j2c_outer) {
    Screen_anon4 *self = (Screen_anon4 *)J2C_OBJECT_CALLOC(1, sizeof(Screen_anon4));
    if (!self) return NULL;
    self->__cls = Screen_anon4_CLSID;
    self->j2c_outer = j2c_outer;
    Screen_anon4___init(self);
    return self;
}

/* completo: 0 TODO */
void Screen_anon4_run(Screen_anon4 *self) {
    Screen_cancel(self->j2c_outer);
}

