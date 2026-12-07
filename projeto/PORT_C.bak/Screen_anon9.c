/* j2c v4: Screen_anon9 */
#include "j2c_all.h"

void Screen_anon9___init(Screen_anon9 *self) {
    if (!self) return;
}

Screen_anon9 *Screen_anon9_new(Screen *j2c_outer) {
    Screen_anon9 *self = (Screen_anon9 *)J2C_OBJECT_CALLOC(1, sizeof(Screen_anon9));
    if (!self) return NULL;
    self->__cls = Screen_anon9_CLSID;
    self->j2c_outer = j2c_outer;
    Screen_anon9___init(self);
    return self;
}

/* completo: 0 TODO */
void Screen_anon9_onCompletion(Screen_anon9 *self, MediaPlayer * mp) {
    if ((mp == self->j2c_outer->player)) {
        Screen_endPreview(self->j2c_outer);
    }
}

