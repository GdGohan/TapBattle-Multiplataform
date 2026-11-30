/* j2c v4: Header */
#include "j2c_all.h"

void Header___init(Header *self, int32_t number, bool replace) {
    if (!self) return;
    (self->number = number);
    (self->replace = replace);
}

Header *Header_new(int32_t number, bool replace) {
    Header *self = (Header *)J2C_OBJECT_CALLOC(1, sizeof(Header));
    if (!self) return NULL;
    self->__cls = Header_CLSID;
    Header___init(self, number, replace);
    return self;
}

