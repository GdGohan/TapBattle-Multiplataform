/* j2c v4: OnlineChar */
#include "j2c_all.h"

void OnlineChar___init(OnlineChar *self) {
    if (!self) return;
}

OnlineChar *OnlineChar_new(OnlineStoreActivity *j2c_outer) {
    OnlineChar *self = (OnlineChar *)J2C_OBJECT_CALLOC(1, sizeof(OnlineChar));
    if (!self) return NULL;
    self->__cls = OnlineChar_CLSID;
    self->j2c_outer = j2c_outer;
    self->cropX = 0;
    self->cropY = 0;
    self->cropSize = 128;
    OnlineChar___init(self);
    return self;
}

