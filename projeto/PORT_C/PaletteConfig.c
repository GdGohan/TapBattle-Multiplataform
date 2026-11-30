/* j2c v4: PaletteConfig */
#include "j2c_all.h"

void PaletteConfig___init(PaletteConfig *self) {
    if (!self) return;
}

PaletteConfig *PaletteConfig_new(void) {
    PaletteConfig *self = (PaletteConfig *)J2C_OBJECT_CALLOC(1, sizeof(PaletteConfig));
    if (!self) return NULL;
    self->__cls = PaletteConfig_CLSID;
    self->excluded = J2CList_new();
    PaletteConfig___init(self);
    return self;
}

