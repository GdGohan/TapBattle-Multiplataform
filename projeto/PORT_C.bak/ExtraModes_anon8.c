/* j2c v4: ExtraModes_anon8 */
#include "j2c_all.h"

void ExtraModes_anon8___init(ExtraModes_anon8 *self) {
    if (!self) return;
}

ExtraModes_anon8 *ExtraModes_anon8_new(void) {
    ExtraModes_anon8 *self = (ExtraModes_anon8 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon8));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon8_CLSID;
    ExtraModes_anon8___init(self);
    return self;
}

/* completo: 0 TODO */
void ExtraModes_anon8_run(ExtraModes_anon8 *self) {
    ExtraModes_cancel();
}

