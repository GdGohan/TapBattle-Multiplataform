/* j2c v4: Rule */
#include "j2c_all.h"

void Rule___init(Rule *self, int32_t se, int32_t back, int32_t newBack) {
    if (!self) return;
    (self->se = se);
    (self->back = back);
    (self->newBack = newBack);
}

Rule *Rule_new(int32_t se, int32_t back, int32_t newBack) {
    Rule *self = (Rule *)J2C_OBJECT_CALLOC(1, sizeof(Rule));
    if (!self) return NULL;
    self->__cls = Rule_CLSID;
    Rule___init(self, se, back, newBack);
    return self;
}

