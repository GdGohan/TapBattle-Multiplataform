/* j2c v4: LayerBlock */
#include "j2c_all.h"

void LayerBlock___init(LayerBlock *self) {
    if (!self) return;
}

LayerBlock *LayerBlock_new(void) {
    LayerBlock *self = (LayerBlock *)J2C_OBJECT_CALLOC(1, sizeof(LayerBlock));
    if (!self) return NULL;
    self->__cls = LayerBlock_CLSID;
    self->anims = J2CList_new();
    LayerBlock___init(self);
    return self;
}

