/* j2c v4: ExtraModes_anon24 */
#include "j2c_all.h"

void ExtraModes_anon24___init(ExtraModes_anon24 *self) {
    if (!self) return;
}

ExtraModes_anon24 *ExtraModes_anon24_new(void) {
    ExtraModes_anon24 *self = (ExtraModes_anon24 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon24));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon24_CLSID;
    ExtraModes_anon24___init(self);
    return self;
}

/* completo: 0 TODO */
void ExtraModes_anon24_run(ExtraModes_anon24 *self) {
    Stereo_nextVr();
    ExtraModes_buildModeMenu();
}

