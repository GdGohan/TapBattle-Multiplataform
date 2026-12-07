/* j2c v4: ExtraModes_anon13 */
#include "j2c_all.h"

void ExtraModes_anon13___init(ExtraModes_anon13 *self) {
    if (!self) return;
}

ExtraModes_anon13 *ExtraModes_anon13_new(void) {
    ExtraModes_anon13 *self = (ExtraModes_anon13 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon13));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon13_CLSID;
    ExtraModes_anon13___init(self);
    return self;
}

/* completo: 0 TODO */
void ExtraModes_anon13_run(ExtraModes_anon13 *self) {
    ExtraModes_done();
}

