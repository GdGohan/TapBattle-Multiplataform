/* j2c v4: Slide */
#include "j2c_all.h"

void Slide___init(Slide *self) {
    if (!self) return;
}

Slide *Slide_new(void) {
    Slide *self = (Slide *)J2C_OBJECT_CALLOC(1, sizeof(Slide));
    if (!self) return NULL;
    self->__cls = Slide_CLSID;
    self->image = "";
    self->video = "";
    self->text = "";
    self->character = "";
    self->name = "";
    self->side = "";
    self->time = 0;
    self->target = NULL;
    self->tap = false;
    Slide___init(self);
    return self;
}

