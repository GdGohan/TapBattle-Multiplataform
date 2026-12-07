/* j2c v4: ExtraFunction */
#include "j2c_all.h"

void ExtraFunction___init(ExtraFunction *self) {
    if (!self) return;
}

ExtraFunction *ExtraFunction_new(void) {
    ExtraFunction *self = (ExtraFunction *)J2C_OBJECT_CALLOC(1, sizeof(ExtraFunction));
    if (!self) return NULL;
    self->__cls = ExtraFunction_CLSID;
    ExtraFunction___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t ExtraFunction_code(ExtraFunction *self) {
}

