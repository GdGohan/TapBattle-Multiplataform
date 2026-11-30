/* j2c v4: TickState */
#include "j2c_all.h"

void TickState___init(TickState *self) {
    if (!self) return;
}

TickState *TickState_new(void) {
    TickState *self = (TickState *)J2C_OBJECT_CALLOC(1, sizeof(TickState));
    if (!self) return NULL;
    self->__cls = TickState_CLSID;
    TickState___init(self);
    return self;
}

