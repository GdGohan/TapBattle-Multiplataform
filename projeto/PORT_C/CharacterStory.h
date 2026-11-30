/* j2c v4: CharacterStory (de StoryMenuModels.java) */
#ifndef J2C_CHARACTERSTORY_H
#define J2C_CHARACTERSTORY_H

typedef struct CharacterStory {
    int32_t __cls;
    MenuBase * menu;
    J2CList * sagas;
} CharacterStory;


void CharacterStory___init(CharacterStory *self);
CharacterStory *CharacterStory_new(void);
#endif
