/* j2c v4: DpadCfg */
#include "j2c_all.h"

void DpadCfg___init(DpadCfg *self) {
    if (!self) return;
}

DpadCfg *DpadCfg_new(void) {
    DpadCfg *self = (DpadCfg *)J2C_OBJECT_CALLOC(1, sizeof(DpadCfg));
    if (!self) return NULL;
    self->__cls = DpadCfg_CLSID;
    DpadCfg___init(self);
    return self;
}

