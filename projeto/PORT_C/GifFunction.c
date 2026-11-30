/* j2c v4: GifFunction */
#include "j2c_all.h"

void GifFunction___init(GifFunction *self) {
    if (!self) return;
}

GifFunction *GifFunction_new(void) {
    GifFunction *self = (GifFunction *)J2C_OBJECT_CALLOC(1, sizeof(GifFunction));
    if (!self) return NULL;
    self->__cls = GifFunction_CLSID;
    GifFunction___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t GifFunction_code(GifFunction *self) {
    return 61;
}

