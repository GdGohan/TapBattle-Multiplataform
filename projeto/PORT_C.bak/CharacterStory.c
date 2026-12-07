/* j2c v4: CharacterStory */
#include "j2c_all.h"

void CharacterStory___init(CharacterStory *self) {
    if (!self) return;
}

CharacterStory *CharacterStory_new(void) {
    CharacterStory *self = (CharacterStory *)J2C_OBJECT_CALLOC(1, sizeof(CharacterStory));
    if (!self) return NULL;
    self->__cls = CharacterStory_CLSID;
    self->sagas = J2CList_new();
    CharacterStory___init(self);
    return self;
}

