/* j2c v4: ButtonCfg */
#include "j2c_all.h"

void ButtonCfg___init(ButtonCfg *self) {
    if (!self) return;
}

ButtonCfg *ButtonCfg_new(void) {
    ButtonCfg *self = (ButtonCfg *)J2C_OBJECT_CALLOC(1, sizeof(ButtonCfg));
    if (!self) return NULL;
    self->__cls = ButtonCfg_CLSID;
    ButtonCfg___init(self);
    return self;
}

