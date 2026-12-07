/* j2c v4: Event */
#include "j2c_all.h"

void Event___init(Event *self) {
    if (!self) return;
}

Event *Event_new(void) {
    Event *self = (Event *)J2C_OBJECT_CALLOC(1, sizeof(Event));
    if (!self) return NULL;
    self->__cls = Event_CLSID;
    self->name = "";
    self->desc = "";
    self->cpu = J2C_NEWARR(int32_t, 0);
    self->back = NULL;
    self->player = (-1);
    self->cpuLevel = (-1);
    self->rewardZeni = 0;
    self->repeat = true;
    self->start = 0;
    self->end = Long_MAX_VALUE;
    Event___init(self);
    return self;
}

