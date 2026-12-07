/* j2c v4: MoveData_2 */
#include "j2c_all.h"

void MoveData_2___init(MoveData_2 *self) {
    if (!self) return;
}

MoveData_2 *MoveData_2_new(void) {
    MoveData_2 *self = (MoveData_2 *)J2C_OBJECT_CALLOC(1, sizeof(MoveData_2));
    if (!self) return NULL;
    self->__cls = MoveData_2_CLSID;
    MoveData_2___init(self);
    return self;
}

/* completo: 0 TODO */
bool MoveData_2_hasAny(MoveData_2 *self) {
    return (((self->hasXSpeed || self->hasYSpeed) || self->hasXAccel) || self->hasYAccel);
}

