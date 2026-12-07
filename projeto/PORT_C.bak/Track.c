/* j2c v4: Track */
#include "j2c_all.h"

void Track___init(Track *self, const char * file, const char * name, bool available) {
    if (!self) return;
    (self->file = J2C_strkeep(file));
    (self->name = J2C_strkeep(name));
    (self->available = available);
}

Track *Track_new(const char * file, const char * name, bool available) {
    Track *self = (Track *)J2C_OBJECT_CALLOC(1, sizeof(Track));
    if (!self) return NULL;
    self->__cls = Track_CLSID;
    Track___init(self, file, name, available);
    return self;
}

