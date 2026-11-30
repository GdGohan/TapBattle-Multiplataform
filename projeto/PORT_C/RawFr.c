/* j2c v4: RawFr */
#include "j2c_all.h"

void RawFr___init(RawFr *self) {
    if (!self) return;
}

RawFr *RawFr_new(void) {
    RawFr *self = (RawFr *)J2C_OBJECT_CALLOC(1, sizeof(RawFr));
    if (!self) return NULL;
    self->__cls = RawFr_CLSID;
    RawFr___init(self);
    return self;
}

