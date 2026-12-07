/* j2c v4: StoryCharacter (de StoryMode.java) */
#ifndef J2C_STORYCHARACTER_H
#define J2C_STORYCHARACTER_H

typedef struct StoryCharacter {
    int32_t __cls;
    J2CList * frames;
    int32_t dialogs;
    int32_t fights;
    int32_t rounds;
    int32_t boss;
} StoryCharacter;


void StoryCharacter___init(StoryCharacter *self);
StoryCharacter *StoryCharacter_new(void);
#endif
