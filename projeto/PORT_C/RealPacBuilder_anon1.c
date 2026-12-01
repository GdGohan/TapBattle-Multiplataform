/* j2c v4: RealPacBuilder_anon1 */
#include "j2c_all.h"

void RealPacBuilder_anon1___init(RealPacBuilder_anon1 *self) {
    if (!self) return;
}

RealPacBuilder_anon1 *RealPacBuilder_anon1_new(void) {
    RealPacBuilder_anon1 *self = (RealPacBuilder_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(RealPacBuilder_anon1));
    if (!self) return NULL;
    self->__cls = RealPacBuilder_anon1_CLSID;
    RealPacBuilder_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t RealPacBuilder_anon1_compare(RealPacBuilder_anon1 *self, File * a, File * b) {
    return J2C_cmpStrIC(File_getName(a), File_getName(b));
}

