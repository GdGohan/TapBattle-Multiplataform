/* j2c v4: Mod */
#include "j2c_all.h"

void Mod___init(Mod *self) {
    if (!self) return;
}

Mod *Mod_new(void) {
    Mod *self = (Mod *)J2C_OBJECT_CALLOC(1, sizeof(Mod));
    if (!self) return NULL;
    self->__cls = Mod_CLSID;
    self->name = "";
    self->description = "";
    self->price = "0";
    self->thumb = "";
    self->pac1 = "";
    self->pac2 = "";
    self->pac3 = "";
    Mod___init(self);
    return self;
}

