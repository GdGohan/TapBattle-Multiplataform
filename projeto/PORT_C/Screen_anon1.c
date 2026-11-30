/* j2c v4: Screen_anon1 */
#include "j2c_all.h"

void Screen_anon1___init(Screen_anon1 *self) {
    if (!self) return;
}

Screen_anon1 *Screen_anon1_new(Screen *j2c_outer) {
    Screen_anon1 *self = (Screen_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(Screen_anon1));
    if (!self) return NULL;
    self->__cls = Screen_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    Screen_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void Screen_anon1_run(Screen_anon1 *self) {
    Screen_onTick(self->j2c_outer);
}

