/* j2c v4: OptData_2 */
#include "j2c_all.h"

void OptData_2___init(OptData_2 *self) {
    if (!self) return;
}

OptData_2 *OptData_2_new(void) {
    OptData_2 *self = (OptData_2 *)J2C_OBJECT_CALLOC(1, sizeof(OptData_2));
    if (!self) return NULL;
    self->__cls = OptData_2_CLSID;
    self->data = J2C_NEWARR(int32_t, 4);
    OptData_2___init(self);
    return self;
}

