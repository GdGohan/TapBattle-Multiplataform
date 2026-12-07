/* j2c v4: PacData */
#include "j2c_all.h"

void PacData___init(PacData *self) {
    if (!self) return;
}

PacData *PacData_new(void) {
    PacData *self = (PacData *)J2C_OBJECT_CALLOC(1, sizeof(PacData));
    if (!self) return NULL;
    self->__cls = PacData_CLSID;
    self->images = J2CList_new();
    self->isChar = true;
    PacData___init(self);
    return self;
}

