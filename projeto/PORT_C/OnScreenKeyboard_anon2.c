/* j2c v4: OnScreenKeyboard_anon2 */
#include "j2c_all.h"

void OnScreenKeyboard_anon2___init(OnScreenKeyboard_anon2 *self) {
    if (!self) return;
}

OnScreenKeyboard_anon2 *OnScreenKeyboard_anon2_new(OnScreenKeyboard *j2c_outer, int32_t j2c_cap_kind, const char * j2c_cap_label) {
    OnScreenKeyboard_anon2 *self = (OnScreenKeyboard_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(OnScreenKeyboard_anon2));
    if (!self) return NULL;
    self->__cls = OnScreenKeyboard_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    self->kind = j2c_cap_kind;
    self->label = J2C_strkeep(j2c_cap_label);
    OnScreenKeyboard_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void OnScreenKeyboard_anon2_onClick(OnScreenKeyboard_anon2 *self, View * v) {
    OnScreenKeyboard_press(self->j2c_outer, self->label, self->kind);
}

