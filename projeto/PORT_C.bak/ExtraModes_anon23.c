/* j2c v4: ExtraModes_anon23 */
#include "j2c_all.h"

void ExtraModes_anon23___init(ExtraModes_anon23 *self) {
    if (!self) return;
}

ExtraModes_anon23 *ExtraModes_anon23_new(void) {
    ExtraModes_anon23 *self = (ExtraModes_anon23 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon23));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon23_CLSID;
    ExtraModes_anon23___init(self);
    return self;
}

/* completo: 0 TODO */
void ExtraModes_anon23_run(ExtraModes_anon23 *self) {
    Stereo_nextCamera();
    ExtraModes_buildModeMenu();
}

