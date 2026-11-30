/* j2c v4: Frame */
#include "j2c_all.h"

void Frame___init(Frame *self) {
    if (!self) return;
}

Frame *Frame_new(void) {
    Frame *self = (Frame *)J2C_OBJECT_CALLOC(1, sizeof(Frame));
    if (!self) return NULL;
    self->__cls = Frame_CLSID;
    Frame___init(self);
    return self;
}

