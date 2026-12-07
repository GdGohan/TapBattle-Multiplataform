/* j2c v4: AnimEvent */
#include "j2c_all.h"

void AnimEvent___init(AnimEvent *self) {
    if (!self) return;
}

AnimEvent *AnimEvent_new(void) {
    AnimEvent *self = (AnimEvent *)J2C_OBJECT_CALLOC(1, sizeof(AnimEvent));
    if (!self) return NULL;
    self->__cls = AnimEvent_CLSID;
    self->scale = 1.0f;
    self->alpha = 1.0f;
    self->rotation = 0.0f;
    self->layer = 0;
    self->sprIndex = (-1);
    self->sprAno = (-1);
    self->sprPat = 0;
    AnimEvent___init(self);
    return self;
}

