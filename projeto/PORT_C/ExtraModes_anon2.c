/* j2c v4: ExtraModes_anon2 */
#include "j2c_all.h"

void ExtraModes_anon2___init(ExtraModes_anon2 *self) {
    if (!self) return;
}

ExtraModes_anon2 *ExtraModes_anon2_new(Runnable * j2c_cap_action) {
    ExtraModes_anon2 *self = (ExtraModes_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon2));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon2_CLSID;
    self->action = j2c_cap_action;
    ExtraModes_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void ExtraModes_anon2_onClick(ExtraModes_anon2 *self, View * v) {
    j2c_virt_run_0((void *)(self->action));
}

