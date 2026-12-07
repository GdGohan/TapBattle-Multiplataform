/* j2c v4: RazData_2 */
#include "j2c_all.h"

void RazData_2___init(RazData_2 *self) {
    if (!self) return;
}

RazData_2 *RazData_2_new(void) {
    RazData_2 *self = (RazData_2 *)J2C_OBJECT_CALLOC(1, sizeof(RazData_2));
    if (!self) return NULL;
    self->__cls = RazData_2_CLSID;
    RazData_2___init(self);
    return self;
}

