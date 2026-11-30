/* j2c v4: SprBuilder_anon3 */
#include "j2c_all.h"

void SprBuilder_anon3___init(SprBuilder_anon3 *self) {
    if (!self) return;
}

SprBuilder_anon3 *SprBuilder_anon3_new(void) {
    SprBuilder_anon3 *self = (SprBuilder_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(SprBuilder_anon3));
    if (!self) return NULL;
    self->__cls = SprBuilder_anon3_CLSID;
    SprBuilder_anon3___init(self);
    return self;
}

/* parcial: 1 TODO */
int32_t SprBuilder_anon3_compare(SprBuilder_anon3 *self, AnimBlock * a, AnimBlock * b) {
    return J2C_TODO("Java boxed static API", "Integer.compare");
}

