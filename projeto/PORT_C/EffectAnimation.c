/* j2c v4: EffectAnimation */
#include "j2c_all.h"

void EffectAnimation___init(EffectAnimation *self) {
    if (!self) return;
}

EffectAnimation *EffectAnimation_new(void) {
    EffectAnimation *self = (EffectAnimation *)J2C_OBJECT_CALLOC(1, sizeof(EffectAnimation));
    if (!self) return NULL;
    self->__cls = EffectAnimation_CLSID;
    self->frames = J2CList_new();
    self->loop = 1;
    EffectAnimation___init(self);
    return self;
}

