/* j2c v4: Data */
#include "j2c_all.h"

void Data___init(Data *self) {
    if (!self) return;
}

Data *Data_new(void) {
    Data *self = (Data *)J2C_OBJECT_CALLOC(1, sizeof(Data));
    if (!self) return NULL;
    self->__cls = Data_CLSID;
    Data___init(self);
    return self;
}

