/* j2c v4: Ptr */
#include "j2c_all.h"

void Ptr___init(Ptr *self) {
    if (!self) return;
}

Ptr *Ptr_new(void) {
    Ptr *self = (Ptr *)J2C_OBJECT_CALLOC(1, sizeof(Ptr));
    if (!self) return NULL;
    self->__cls = Ptr_CLSID;
    self->size = 4;
    self->type = 5126;
    self->stride = 0;
    Ptr___init(self);
    return self;
}

