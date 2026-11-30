/* j2c v4: AccentCombo */
#include "j2c_all.h"

void AccentCombo___init(AccentCombo *self, uint16_t base, uint16_t accent, float offsetY) {
    if (!self) return;
    (self->base = base);
    (self->accent = accent);
    (self->accentOffsetY = offsetY);
}

AccentCombo *AccentCombo_new(uint16_t base, uint16_t accent, float offsetY) {
    AccentCombo *self = (AccentCombo *)J2C_OBJECT_CALLOC(1, sizeof(AccentCombo));
    if (!self) return NULL;
    self->__cls = AccentCombo_CLSID;
    AccentCombo___init(self, base, accent, offsetY);
    return self;
}

