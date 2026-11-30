/* j2c v4: Combo */
#include "j2c_all.h"

void Combo___init(Combo *self) {
    if (!self) return;
}

Combo *Combo_new(void) {
    Combo *self = (Combo *)J2C_OBJECT_CALLOC(1, sizeof(Combo));
    if (!self) return NULL;
    self->__cls = Combo_CLSID;
    self->ano = (-1);
    self->type = (-1);
    self->window = (-1);
    Combo___init(self);
    return self;
}

