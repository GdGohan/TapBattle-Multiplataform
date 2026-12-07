/* j2c v4: Episode */
#include "j2c_all.h"

void Episode___init(Episode *self) {
    if (!self) return;
}

Episode *Episode_new(void) {
    Episode *self = (Episode *)J2C_OBJECT_CALLOC(1, sizeof(Episode));
    if (!self) return NULL;
    self->__cls = Episode_CLSID;
    self->boss = (-1);
    self->dialogs = (-1);
    self->iStageMax = (-1);
    self->playerSynchro = (-1);
    self->cpuSynchro = (-1);
    Episode___init(self);
    return self;
}

