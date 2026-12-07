/* j2c v4: ModEntry */
#include "j2c_all.h"

void ModEntry___init(ModEntry *self) {
    if (!self) return;
}

ModEntry *ModEntry_new(void) {
    ModEntry *self = (ModEntry *)J2C_OBJECT_CALLOC(1, sizeof(ModEntry));
    if (!self) return NULL;
    self->__cls = ModEntry_CLSID;
    self->author = "";
    self->desc = "";
    ModEntry___init(self);
    return self;
}

