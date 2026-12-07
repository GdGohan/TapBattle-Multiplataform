/* j2c v4: MoveData */
#include "j2c_all.h"

void MoveData___init(MoveData *self) {
    if (!self) return;
}

MoveData *MoveData_new(void) {
    MoveData *self = (MoveData *)J2C_OBJECT_CALLOC(1, sizeof(MoveData));
    if (!self) return NULL;
    self->__cls = MoveData_CLSID;
    MoveData___init(self);
    return self;
}

/* completo: 0 TODO */
bool MoveData_hasAny(MoveData *self) {
    return (((self->hasXSpeed || self->hasYSpeed) || self->hasXAccel) || self->hasYAccel);
}

