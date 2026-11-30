/* j2c v4: ComboEngine_anon1 */
#include "j2c_all.h"

void ComboEngine_anon1___init(ComboEngine_anon1 *self) {
    if (!self) return;
}

ComboEngine_anon1 *ComboEngine_anon1_new(void) {
    ComboEngine_anon1 *self = (ComboEngine_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(ComboEngine_anon1));
    if (!self) return NULL;
    self->__cls = ComboEngine_anon1_CLSID;
    ComboEngine_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t ComboEngine_anon1_compare(ComboEngine_anon1 *self, Combo * a, Combo * b) {
    if ((a->priority != b->priority)) {
        return (b->priority - a->priority);
    }
    return (J2C_ALEN(b->seq) - J2C_ALEN(a->seq));
}

