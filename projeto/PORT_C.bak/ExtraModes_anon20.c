/* j2c v4: ExtraModes_anon20 */
#include "j2c_all.h"

void ExtraModes_anon20___init(ExtraModes_anon20 *self) {
    if (!self) return;
}

ExtraModes_anon20 *ExtraModes_anon20_new(void) {
    ExtraModes_anon20 *self = (ExtraModes_anon20 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon20));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon20_CLSID;
    ExtraModes_anon20___init(self);
    return self;
}

/* completo: 0 TODO */
void ExtraModes_anon20_onClick(ExtraModes_anon20 *self, View * v) {
    ExtraModes_endIntro();
}

