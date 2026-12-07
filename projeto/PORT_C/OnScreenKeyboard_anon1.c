/* j2c v4: OnScreenKeyboard_anon1 */
#include "j2c_all.h"

void OnScreenKeyboard_anon1___init(OnScreenKeyboard_anon1 *self) {
    if (!self) return;
}

OnScreenKeyboard_anon1 *OnScreenKeyboard_anon1_new(OnScreenKeyboard *j2c_outer, int32_t j2c_cap_idx) {
    OnScreenKeyboard_anon1 *self = (OnScreenKeyboard_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(OnScreenKeyboard_anon1));
    if (!self) return NULL;
    self->__cls = OnScreenKeyboard_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    self->idx = j2c_cap_idx;
    OnScreenKeyboard_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void OnScreenKeyboard_anon1_onClick(OnScreenKeyboard_anon1 *self, View * v) {
    OnScreenKeyboard_select(self->j2c_outer, self->idx);
}

