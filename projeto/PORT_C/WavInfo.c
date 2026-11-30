/* j2c v4: WavInfo */
#include "j2c_all.h"

void WavInfo___init(WavInfo *self) {
    if (!self) return;
}

WavInfo *WavInfo_new(void) {
    WavInfo *self = (WavInfo *)J2C_OBJECT_CALLOC(1, sizeof(WavInfo));
    if (!self) return NULL;
    self->__cls = WavInfo_CLSID;
    self->dataOff = (-1);
    WavInfo___init(self);
    return self;
}

