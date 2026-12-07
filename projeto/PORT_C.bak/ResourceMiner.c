/* j2c v4: ResourceMiner */
#include "j2c_all.h"

void ResourceMiner___init(ResourceMiner *self) {
    if (!self) return;
}

ResourceMiner *ResourceMiner_new(void) {
    ResourceMiner *self = (ResourceMiner *)J2C_OBJECT_CALLOC(1, sizeof(ResourceMiner));
    if (!self) return NULL;
    self->__cls = ResourceMiner_CLSID;
    ResourceMiner___init(self);
    return self;
}

