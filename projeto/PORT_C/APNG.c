/* j2c v4: APNG */
#include "j2c_all.h"

void APNG___init(APNG *self) {
    if (!self) return;
}

APNG *APNG_new(void) {
    APNG *self = (APNG *)J2C_OBJECT_CALLOC(1, sizeof(APNG));
    if (!self) return NULL;
    self->__cls = APNG_CLSID;
    self->frames2 = J2CList_new();
    self->extraChunks = J2CList_new();
    APNG___init(self);
    return self;
}

