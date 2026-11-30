/* j2c v4: Saga */
#include "j2c_all.h"

void Saga___init(Saga *self) {
    if (!self) return;
}

Saga *Saga_new(void) {
    Saga *self = (Saga *)J2C_OBJECT_CALLOC(1, sizeof(Saga));
    if (!self) return NULL;
    self->__cls = Saga_CLSID;
    self->iStageMax = (-1);
    self->boss = (-1);
    self->dialogs = (-1);
    self->episodes = J2CList_new();
    self->playerSynchro = (-1);
    self->cpuSynchro = (-1);
    Saga___init(self);
    return self;
}

