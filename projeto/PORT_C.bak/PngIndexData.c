/* j2c v4: PngIndexData */
#include "j2c_all.h"

void PngIndexData___init(PngIndexData *self) {
    if (!self) return;
}

PngIndexData *PngIndexData_new(void) {
    PngIndexData *self = (PngIndexData *)J2C_OBJECT_CALLOC(1, sizeof(PngIndexData));
    if (!self) return NULL;
    self->__cls = PngIndexData_CLSID;
    PngIndexData___init(self);
    return self;
}

