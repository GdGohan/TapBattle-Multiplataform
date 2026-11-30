/* j2c v4: ResolvedFr */
#include "j2c_all.h"

void ResolvedFr___init(ResolvedFr *self) {
    if (!self) return;
}

ResolvedFr *ResolvedFr_new(void) {
    ResolvedFr *self = (ResolvedFr *)J2C_OBJECT_CALLOC(1, sizeof(ResolvedFr));
    if (!self) return NULL;
    self->__cls = ResolvedFr_CLSID;
    ResolvedFr___init(self);
    return self;
}

