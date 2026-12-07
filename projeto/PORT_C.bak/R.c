/* j2c v4: R */
#include "j2c_all.h"

void R___init(R *self) {
    if (!self) return;
}

R *R_new(void) {
    R *self = (R *)J2C_OBJECT_CALLOC(1, sizeof(R));
    if (!self) return NULL;
    self->__cls = R_CLSID;
    R___init(self);
    return self;
}

