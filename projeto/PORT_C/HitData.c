/* j2c v4: HitData */
#include "j2c_all.h"

void HitData___init(HitData *self) {
    if (!self) return;
}

HitData *HitData_new(void) {
    HitData *self = (HitData *)J2C_OBJECT_CALLOC(1, sizeof(HitData));
    if (!self) return NULL;
    self->__cls = HitData_CLSID;
    HitData___init(self);
    return self;
}

