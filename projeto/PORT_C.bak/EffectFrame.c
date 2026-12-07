/* j2c v4: EffectFrame */
#include "j2c_all.h"

void EffectFrame___init(EffectFrame *self) {
    if (!self) return;
}

EffectFrame *EffectFrame_new(void) {
    EffectFrame *self = (EffectFrame *)J2C_OBJECT_CALLOC(1, sizeof(EffectFrame));
    if (!self) return NULL;
    self->__cls = EffectFrame_CLSID;
    self->xscale = 1.0f;
    self->yscale = 1.0f;
    self->angle = 0.0f;
    self->colorR = 255;
    self->colorG = 255;
    self->colorB = 255;
    self->colorA = 255;
    self->localVertex = J2C_NEWARR(int32_t, 10);
    EffectFrame___init(self);
    return self;
}

