/* j2c v4: Wall */
#include "j2c_all.h"

void Wall___init(Wall *self) {
    if (!self) return;
}

Wall *Wall_new(void) {
    Wall *self = (Wall *)J2C_OBJECT_CALLOC(1, sizeof(Wall));
    if (!self) return NULL;
    self->__cls = Wall_CLSID;
    self->back = (-1);
    self->side = 2;
    self->hp = 30;
    self->dmg = 100;
    self->edge = 40;
    self->tile = (-1);
    self->step = 1;
    self->max = 1;
    self->se = (-1);
    self->limit = 0;
    Wall___init(self);
    return self;
}

