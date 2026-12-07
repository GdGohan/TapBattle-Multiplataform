/* j2c v4: TRule */
#include "j2c_all.h"

void TRule___init(TRule *self) {
    if (!self) return;
}

TRule *TRule_new(void) {
    TRule *self = (TRule *)J2C_OBJECT_CALLOC(1, sizeof(TRule));
    if (!self) return NULL;
    self->__cls = TRule_CLSID;
    self->life = (-1);
    self->synchro = (-1);
    self->speed = 0;
    self->afterAno = (-1);
    TRule___init(self);
    return self;
}

