/* j2c v4: RazData */
#include "j2c_all.h"

void RazData___init(RazData *self) {
    if (!self) return;
}

RazData *RazData_new(void) {
    RazData *self = (RazData *)J2C_OBJECT_CALLOC(1, sizeof(RazData));
    if (!self) return NULL;
    self->__cls = RazData_CLSID;
    RazData___init(self);
    return self;
}

