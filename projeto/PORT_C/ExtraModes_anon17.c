/* j2c v4: ExtraModes_anon17 */
#include "j2c_all.h"

void ExtraModes_anon17___init(ExtraModes_anon17 *self) {
    if (!self) return;
}

ExtraModes_anon17 *ExtraModes_anon17_new(void) {
    ExtraModes_anon17 *self = (ExtraModes_anon17 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon17));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon17_CLSID;
    ExtraModes_anon17___init(self);
    return self;
}

/* completo: 0 TODO */
bool ExtraModes_anon17_onError(ExtraModes_anon17 *self, MediaPlayer * mp, int32_t w, int32_t e) {
    ExtraModes_nextSlide();
    return true;
}

