/* j2c v4: StoryMenuModels */
#include "j2c_all.h"

void StoryMenuModels___init(StoryMenuModels *self) {
    if (!self) return;
}

StoryMenuModels *StoryMenuModels_new(void) {
    StoryMenuModels *self = (StoryMenuModels *)J2C_OBJECT_CALLOC(1, sizeof(StoryMenuModels));
    if (!self) return NULL;
    self->__cls = StoryMenuModels_CLSID;
    StoryMenuModels___init(self);
    return self;
}

