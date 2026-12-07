/* j2c v4: Picker_anon2 */
#include "j2c_all.h"

void Picker_anon2___init(Picker_anon2 *self) {
    if (!self) return;
}

Picker_anon2 *Picker_anon2_new(Picker *j2c_outer, int32_t j2c_cap_index) {
    Picker_anon2 *self = (Picker_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(Picker_anon2));
    if (!self) return NULL;
    self->__cls = Picker_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    self->index = j2c_cap_index;
    Picker_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void Picker_anon2_onClick(Picker_anon2 *self, View * v) {
    if ((self->index != self->j2c_outer->armed)) {
        Picker_arm(self->j2c_outer, self->index);
    }
}

