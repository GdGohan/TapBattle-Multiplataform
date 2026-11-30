/* j2c v4: Picker_anon3 */
#include "j2c_all.h"

void Picker_anon3___init(Picker_anon3 *self) {
    if (!self) return;
}

Picker_anon3 *Picker_anon3_new(Picker *j2c_outer) {
    Picker_anon3 *self = (Picker_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(Picker_anon3));
    if (!self) return NULL;
    self->__cls = Picker_anon3_CLSID;
    self->j2c_outer = j2c_outer;
    Picker_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void Picker_anon3_run(Picker_anon3 *self) {
    Picker_cancel(self->j2c_outer);
}

