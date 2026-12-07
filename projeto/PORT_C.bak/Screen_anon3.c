/* j2c v4: Screen_anon3 */
#include "j2c_all.h"

void Screen_anon3___init(Screen_anon3 *self) {
    if (!self) return;
}

Screen_anon3 *Screen_anon3_new(Screen *j2c_outer) {
    Screen_anon3 *self = (Screen_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(Screen_anon3));
    if (!self) return NULL;
    self->__cls = Screen_anon3_CLSID;
    self->j2c_outer = j2c_outer;
    Screen_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void Screen_anon3_onItemClick(Screen_anon3 *self, AdapterView * p, View * v, int32_t position, int64_t id) {
    Screen_tap(self->j2c_outer, position);
}

