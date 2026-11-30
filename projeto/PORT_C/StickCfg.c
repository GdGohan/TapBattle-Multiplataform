/* j2c v4: StickCfg */
#include "j2c_all.h"

void StickCfg___init(StickCfg *self) {
    if (!self) return;
}

StickCfg *StickCfg_new(void) {
    StickCfg *self = (StickCfg *)J2C_OBJECT_CALLOC(1, sizeof(StickCfg));
    if (!self) return NULL;
    self->__cls = StickCfg_CLSID;
    StickCfg___init(self);
    return self;
}

