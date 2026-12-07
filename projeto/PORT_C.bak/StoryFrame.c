/* j2c v4: StoryFrame */
#include "j2c_all.h"

void StoryFrame___init(StoryFrame *self) {
    if (!self) return;
}

StoryFrame *StoryFrame_new(void) {
    StoryFrame *self = (StoryFrame *)J2C_OBJECT_CALLOC(1, sizeof(StoryFrame));
    if (!self) return NULL;
    self->__cls = StoryFrame_CLSID;
    self->triggers = J2CList_new();
    self->dialogs = (-1);
    self->rounds = (-1);
    self->boss = (-1);
    self->triggerp = true;
    self->duration = 5;
    StoryFrame___init(self);
    return self;
}

