/* j2c v4: ExtraModes_anon5 */
#include "j2c_all.h"

void ExtraModes_anon5___init(ExtraModes_anon5 *self) {
    if (!self) return;
}

ExtraModes_anon5 *ExtraModes_anon5_new(void) {
    ExtraModes_anon5 *self = (ExtraModes_anon5 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon5));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon5_CLSID;
    ExtraModes_anon5___init(self);
    return self;
}

/* completo: 0 TODO */
void ExtraModes_anon5_run(ExtraModes_anon5 *self) {
    (ExtraModes_mode = ExtraModes_TOURNAMENT);
    ExtraModes_done();
}

