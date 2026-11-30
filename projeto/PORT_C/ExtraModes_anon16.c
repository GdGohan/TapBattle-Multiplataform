/* j2c v4: ExtraModes_anon16 */
#include "j2c_all.h"

void ExtraModes_anon16___init(ExtraModes_anon16 *self) {
    if (!self) return;
}

ExtraModes_anon16 *ExtraModes_anon16_new(void) {
    ExtraModes_anon16 *self = (ExtraModes_anon16 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon16));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon16_CLSID;
    ExtraModes_anon16___init(self);
    return self;
}

/* completo: 0 TODO */
void ExtraModes_anon16_onCompletion(ExtraModes_anon16 *self, MediaPlayer * mp) {
    ExtraModes_nextSlide();
}

