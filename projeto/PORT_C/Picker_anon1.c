/* j2c v4: Picker_anon1 */
#include "j2c_all.h"

void Picker_anon1___init(Picker_anon1 *self) {
    if (!self) return;
}

Picker_anon1 *Picker_anon1_new(Picker *j2c_outer) {
    Picker_anon1 *self = (Picker_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(Picker_anon1));
    if (!self) return NULL;
    self->__cls = Picker_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    Picker_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void Picker_anon1_onLeft(Picker_anon1 *self) {
    Picker_step(self->j2c_outer, (-1));
}

/* completo: 0 TODO */
void Picker_anon1_onRight(Picker_anon1 *self) {
    Picker_step(self->j2c_outer, 1);
}

/* completo: 0 TODO */
void Picker_anon1_onUp(Picker_anon1 *self) {
    Picker_step(self->j2c_outer, (-1));
}

/* completo: 0 TODO */
void Picker_anon1_onDown(Picker_anon1 *self) {
    Picker_step(self->j2c_outer, 1);
}

/* completo: 0 TODO */
void Picker_anon1_onConfirm(Picker_anon1 *self) {
    if ((self->j2c_outer->armed < 0)) {
        Picker_arm(self->j2c_outer, 0);
    } else {
        Picker_pick(self->j2c_outer, self->j2c_outer->armed);
    }
}

/* completo: 0 TODO */
void Picker_anon1_onCancel(Picker_anon1 *self) {
    Picker_cancel(self->j2c_outer);
}

