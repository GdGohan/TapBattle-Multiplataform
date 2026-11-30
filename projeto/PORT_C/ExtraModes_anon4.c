/* j2c v4: ExtraModes_anon4 */
#include "j2c_all.h"

void ExtraModes_anon4___init(ExtraModes_anon4 *self) {
    if (!self) return;
}

ExtraModes_anon4 *ExtraModes_anon4_new(void) {
    ExtraModes_anon4 *self = (ExtraModes_anon4 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon4));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon4_CLSID;
    ExtraModes_anon4___init(self);
    return self;
}

/* completo: 0 TODO */
void ExtraModes_anon4_run(ExtraModes_anon4 *self) {
    (ExtraModes_mode = ExtraModes_NONE);
    ExtraModes_done();
}

