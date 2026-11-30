/* j2c v4: ExtraModes_anon10 */
#include "j2c_all.h"

void ExtraModes_anon10___init(ExtraModes_anon10 *self) {
    if (!self) return;
}

ExtraModes_anon10 *ExtraModes_anon10_new(void) {
    ExtraModes_anon10 *self = (ExtraModes_anon10 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon10));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon10_CLSID;
    ExtraModes_anon10___init(self);
    return self;
}

/* completo: 0 TODO */
void ExtraModes_anon10_run(ExtraModes_anon10 *self) {
    (ExtraModes_backAction = NULL);
    ExtraModes_buildModeMenu();
}

