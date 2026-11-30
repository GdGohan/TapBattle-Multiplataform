/* j2c v4: Link */
#include "j2c_all.h"

void Link___init(Link *self) {
    if (!self) return;
}

Link *Link_new(void) {
    Link *self = (Link *)J2C_OBJECT_CALLOC(1, sizeof(Link));
    if (!self) return NULL;
    self->__cls = Link_CLSID;
    Link___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t Link_flag4(Link *self) {
    return (((self->spawnPos & 1) | ((self->xy & 1) << 2)) | ((self->mpt & 1) << 3));
}

