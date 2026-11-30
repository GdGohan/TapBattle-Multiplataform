/* j2c v4: PacSpriteReader_anon1 */
#include "j2c_all.h"

void PacSpriteReader_anon1___init(PacSpriteReader_anon1 *self) {
    if (!self) return;
}

PacSpriteReader_anon1 *PacSpriteReader_anon1_new(void) {
    PacSpriteReader_anon1 *self = (PacSpriteReader_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(PacSpriteReader_anon1));
    if (!self) return NULL;
    self->__cls = PacSpriteReader_anon1_CLSID;
    PacSpriteReader_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t PacSpriteReader_anon1_compare(PacSpriteReader_anon1 *self, const char * a, const char * b) {
    return J2C_TODO("String.compareToIgnoreCase");
}

