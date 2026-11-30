/* j2c v4: VidFunction */
#include "j2c_all.h"

void VidFunction___init(VidFunction *self) {
    if (!self) return;
}

VidFunction *VidFunction_new(void) {
    VidFunction *self = (VidFunction *)J2C_OBJECT_CALLOC(1, sizeof(VidFunction));
    if (!self) return NULL;
    self->__cls = VidFunction_CLSID;
    VidFunction___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t VidFunction_code(VidFunction *self) {
    return 60;
}

