/* j2c v4: Rec */
#include "j2c_all.h"

void Rec___init(Rec *self) {
    if (!self) return;
}

Rec *Rec_new(void) {
    Rec *self = (Rec *)J2C_OBJECT_CALLOC(1, sizeof(Rec));
    if (!self) return NULL;
    self->__cls = Rec_CLSID;
    Rec___init(self);
    return self;
}

