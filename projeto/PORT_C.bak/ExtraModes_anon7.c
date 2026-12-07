/* j2c v4: ExtraModes_anon7 */
#include "j2c_all.h"

void ExtraModes_anon7___init(ExtraModes_anon7 *self) {
    if (!self) return;
}

ExtraModes_anon7 *ExtraModes_anon7_new(void) {
    ExtraModes_anon7 *self = (ExtraModes_anon7 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon7));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon7_CLSID;
    ExtraModes_anon7___init(self);
    return self;
}

/* completo: 0 TODO */
void ExtraModes_anon7_run(ExtraModes_anon7 *self) {
    ExtraModes_buildEventMenu();
}

