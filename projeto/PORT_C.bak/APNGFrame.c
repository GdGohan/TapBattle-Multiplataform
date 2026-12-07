/* j2c v4: APNGFrame */
#include "j2c_all.h"

void APNGFrame___init(APNGFrame *self) {
    if (!self) return;
}

APNGFrame *APNGFrame_new(void) {
    APNGFrame *self = (APNGFrame *)J2C_OBJECT_CALLOC(1, sizeof(APNGFrame));
    if (!self) return NULL;
    self->__cls = APNGFrame_CLSID;
    APNGFrame___init(self);
    return self;
}

