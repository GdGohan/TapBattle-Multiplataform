/* j2c v4: ExtraModes_anon18 */
#include "j2c_all.h"

void ExtraModes_anon18___init(ExtraModes_anon18 *self) {
    if (!self) return;
}

ExtraModes_anon18 *ExtraModes_anon18_new(void) {
    ExtraModes_anon18 *self = (ExtraModes_anon18 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon18));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon18_CLSID;
    ExtraModes_anon18___init(self);
    return self;
}

/* completo: 0 TODO */
void ExtraModes_anon18_onClick(ExtraModes_anon18 *self, View * v) {
    ExtraModes_nextSlide();
}

