/* j2c v4: Screen_anon2 */
#include "j2c_all.h"

void Screen_anon2___init(Screen_anon2 *self) {
    if (!self) return;
}

Screen_anon2 *Screen_anon2_new(Screen *j2c_outer) {
    Screen_anon2 *self = (Screen_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(Screen_anon2));
    if (!self) return NULL;
    self->__cls = Screen_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    Screen_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void Screen_anon2_onLeft(Screen_anon2 *self) {
    Screen_shiftGallery(self->j2c_outer, (-1));
}

/* completo: 0 TODO */
void Screen_anon2_onRight(Screen_anon2 *self) {
    Screen_shiftGallery(self->j2c_outer, 1);
}

/* completo: 0 TODO */
void Screen_anon2_onUp(Screen_anon2 *self) {
    Screen_moveCursor(self->j2c_outer, (-1));
}

/* completo: 0 TODO */
void Screen_anon2_onDown(Screen_anon2 *self) {
    Screen_moveCursor(self->j2c_outer, 1);
}

/* completo: 0 TODO */
void Screen_anon2_onConfirm(Screen_anon2 *self) {
    Screen_tap(self->j2c_outer, self->j2c_outer->cursor);
}

/* completo: 0 TODO */
void Screen_anon2_onCancel(Screen_anon2 *self) {
    Screen_cancel(self->j2c_outer);
}

