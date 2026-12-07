/* j2c v4: AnimBlock */
#include "j2c_all.h"

void AnimBlock___init(AnimBlock *self) {
    if (!self) return;
}

AnimBlock *AnimBlock_new(void) {
    AnimBlock *self = (AnimBlock *)J2C_OBJECT_CALLOC(1, sizeof(AnimBlock));
    if (!self) return NULL;
    self->__cls = AnimBlock_CLSID;
    self->frames = J2CList_new();
    AnimBlock___init(self);
    return self;
}

