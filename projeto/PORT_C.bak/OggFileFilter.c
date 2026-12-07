/* j2c v4: OggFileFilter */
#include "j2c_all.h"

void OggFileFilter___init(OggFileFilter *self) {
    if (!self) return;
}

OggFileFilter *OggFileFilter_new(MusicPlayerActivity *j2c_outer) {
    OggFileFilter *self = (OggFileFilter *)J2C_OBJECT_CALLOC(1, sizeof(OggFileFilter));
    if (!self) return NULL;
    self->__cls = OggFileFilter_CLSID;
    self->j2c_outer = j2c_outer;
    OggFileFilter___init(self);
    return self;
}

/* completo: 0 TODO */
bool OggFileFilter_accept(OggFileFilter *self, File * dir, const char * name) {
    return Str_endsWith(Str_toLower(name), ".ogg");
}

