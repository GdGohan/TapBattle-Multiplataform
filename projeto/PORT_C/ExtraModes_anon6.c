/* j2c v4: ExtraModes_anon6 */
#include "j2c_all.h"

void ExtraModes_anon6___init(ExtraModes_anon6 *self) {
    if (!self) return;
}

ExtraModes_anon6 *ExtraModes_anon6_new(void) {
    ExtraModes_anon6 *self = (ExtraModes_anon6 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon6));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon6_CLSID;
    ExtraModes_anon6___init(self);
    return self;
}

/* completo: 0 TODO */
void ExtraModes_anon6_run(ExtraModes_anon6 *self) {
    (ExtraModes_mode = ExtraModes_MISSION100);
    ExtraModes_done();
}

