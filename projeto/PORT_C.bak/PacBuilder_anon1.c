/* j2c v4: PacBuilder_anon1 */
#include "j2c_all.h"

void PacBuilder_anon1___init(PacBuilder_anon1 *self) {
    if (!self) return;
}

PacBuilder_anon1 *PacBuilder_anon1_new(void) {
    PacBuilder_anon1 *self = (PacBuilder_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(PacBuilder_anon1));
    if (!self) return NULL;
    self->__cls = PacBuilder_anon1_CLSID;
    PacBuilder_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t PacBuilder_anon1_compare(PacBuilder_anon1 *self, File * a, File * b) {
    return Str_compareTo(File_getName(a), File_getName(b));
}

