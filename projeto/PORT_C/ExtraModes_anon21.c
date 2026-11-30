/* j2c v4: ExtraModes_anon21 */
#include "j2c_all.h"

void ExtraModes_anon21___init(ExtraModes_anon21 *self) {
    if (!self) return;
}

ExtraModes_anon21 *ExtraModes_anon21_new(void) {
    ExtraModes_anon21 *self = (ExtraModes_anon21 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon21));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon21_CLSID;
    ExtraModes_anon21___init(self);
    return self;
}

/* completo: 0 TODO */
void ExtraModes_anon21_run(ExtraModes_anon21 *self) {
    ExtraModes_endIntro();
}

