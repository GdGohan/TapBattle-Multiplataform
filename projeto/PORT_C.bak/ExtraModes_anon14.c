/* j2c v4: ExtraModes_anon14 */
#include "j2c_all.h"

void ExtraModes_anon14___init(ExtraModes_anon14 *self) {
    if (!self) return;
}

ExtraModes_anon14 *ExtraModes_anon14_new(void) {
    ExtraModes_anon14 *self = (ExtraModes_anon14 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon14));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon14_CLSID;
    ExtraModes_anon14___init(self);
    return self;
}

/* completo: 0 TODO */
void ExtraModes_anon14_run(ExtraModes_anon14 *self) {
    ExtraModes_cancel();
}

