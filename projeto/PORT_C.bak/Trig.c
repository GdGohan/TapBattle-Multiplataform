/* j2c v4: Trig */
#include "j2c_all.h"

void Trig___init(Trig *self) {
    if (!self) return;
}

Trig *Trig_new(void) {
    Trig *self = (Trig *)J2C_OBJECT_CALLOC(1, sizeof(Trig));
    if (!self) return NULL;
    self->__cls = Trig_CLSID;
    Trig___init(self);
    return self;
}

