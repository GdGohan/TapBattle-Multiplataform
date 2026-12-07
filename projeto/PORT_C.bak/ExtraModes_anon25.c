/* j2c v4: ExtraModes_anon25 */
#include "j2c_all.h"

void ExtraModes_anon25___init(ExtraModes_anon25 *self) {
    if (!self) return;
}

ExtraModes_anon25 *ExtraModes_anon25_new(void) {
    ExtraModes_anon25 *self = (ExtraModes_anon25 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon25));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon25_CLSID;
    ExtraModes_anon25___init(self);
    return self;
}

/* completo: 0 TODO */
void ExtraModes_anon25_run(ExtraModes_anon25 *self) {
    Stereo_nextAnchor();
    ExtraModes_buildModeMenu();
}

