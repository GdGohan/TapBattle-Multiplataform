/* j2c v4: OptData */
#include "j2c_all.h"

void OptData___init(OptData *self) {
    if (!self) return;
}

OptData *OptData_new(void) {
    OptData *self = (OptData *)J2C_OBJECT_CALLOC(1, sizeof(OptData));
    if (!self) return NULL;
    self->__cls = OptData_CLSID;
    self->data = J2C_NEWARR(int32_t, 4);
    OptData___init(self);
    return self;
}

