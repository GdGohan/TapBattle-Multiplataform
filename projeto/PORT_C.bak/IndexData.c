/* j2c v4: IndexData */
#include "j2c_all.h"

void IndexData___init(IndexData *self) {
    if (!self) return;
}

IndexData *IndexData_new(void) {
    IndexData *self = (IndexData *)J2C_OBJECT_CALLOC(1, sizeof(IndexData));
    if (!self) return NULL;
    self->__cls = IndexData_CLSID;
    IndexData___init(self);
    return self;
}

