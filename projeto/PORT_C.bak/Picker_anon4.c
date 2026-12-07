/* j2c v4: Picker_anon4 */
#include "j2c_all.h"

void Picker_anon4___init(Picker_anon4 *self) {
    if (!self) return;
}

Picker_anon4 *Picker_anon4_new(Picker *j2c_outer) {
    Picker_anon4 *self = (Picker_anon4 *)J2C_OBJECT_CALLOC(1, sizeof(Picker_anon4));
    if (!self) return NULL;
    self->__cls = Picker_anon4_CLSID;
    self->j2c_outer = j2c_outer;
    Picker_anon4___init(self);
    return self;
}

/* completo: 0 TODO */
void Picker_anon4_run(Picker_anon4 *self) {
    if ((self->j2c_outer->armed >= 0)) {
        Picker_pick(self->j2c_outer, self->j2c_outer->armed);
    }
}

