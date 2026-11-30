/* j2c v4: ExtraModes_anon22 */
#include "j2c_all.h"

void ExtraModes_anon22___init(ExtraModes_anon22 *self) {
    if (!self) return;
}

ExtraModes_anon22 *ExtraModes_anon22_new(void) {
    ExtraModes_anon22 *self = (ExtraModes_anon22 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon22));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon22_CLSID;
    ExtraModes_anon22___init(self);
    return self;
}

/* completo: 0 TODO */
void ExtraModes_anon22_run(ExtraModes_anon22 *self) {
    ExtraModes_nextSlide();
}

