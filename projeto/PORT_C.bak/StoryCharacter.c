/* j2c v4: StoryCharacter */
#include "j2c_all.h"

void StoryCharacter___init(StoryCharacter *self) {
    if (!self) return;
}

StoryCharacter *StoryCharacter_new(void) {
    StoryCharacter *self = (StoryCharacter *)J2C_OBJECT_CALLOC(1, sizeof(StoryCharacter));
    if (!self) return NULL;
    self->__cls = StoryCharacter_CLSID;
    self->frames = J2CList_new();
    self->dialogs = (-1);
    self->fights = (-1);
    self->rounds = (-1);
    self->boss = (-1);
    StoryCharacter___init(self);
    return self;
}

