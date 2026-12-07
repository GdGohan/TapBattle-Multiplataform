/* j2c v4: HitData_2 */
#include "j2c_all.h"

void HitData_2___init(HitData_2 *self) {
    if (!self) return;
}

HitData_2 *HitData_2_new(void) {
    HitData_2 *self = (HitData_2 *)J2C_OBJECT_CALLOC(1, sizeof(HitData_2));
    if (!self) return NULL;
    self->__cls = HitData_2_CLSID;
    HitData_2___init(self);
    return self;
}

