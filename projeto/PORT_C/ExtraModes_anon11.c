/* j2c v4: ExtraModes_anon11 */
#include "j2c_all.h"

void ExtraModes_anon11___init(ExtraModes_anon11 *self) {
    if (!self) return;
}

ExtraModes_anon11 *ExtraModes_anon11_new(void) {
    ExtraModes_anon11 *self = (ExtraModes_anon11 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon11));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon11_CLSID;
    ExtraModes_anon11___init(self);
    return self;
}

/* completo: 0 TODO */
void ExtraModes_anon11_run(ExtraModes_anon11 *self) {
    (ExtraModes_backAction = NULL);
    ExtraModes_buildModeMenu();
}

