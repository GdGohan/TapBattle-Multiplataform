/* j2c v4: Severity */
#include "j2c_all.h"

int32_t Severity_ERROR;
int32_t Severity_WARNING;
void Severity___init(Severity *self) {
    if (!self) return;
}

Severity *Severity_new(CompileError *j2c_outer) {
    Severity *self = (Severity *)J2C_OBJECT_CALLOC(1, sizeof(Severity));
    if (!self) return NULL;
    self->__cls = Severity_CLSID;
    self->j2c_outer = j2c_outer;
    Severity___init(self);
    return self;
}

