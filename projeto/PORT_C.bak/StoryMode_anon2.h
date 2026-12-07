/* j2c v4: StoryMode_anon2 (de StoryMode.java) */
#ifndef J2C_STORYMODE_ANON2_H
#define J2C_STORYMODE_ANON2_H

typedef struct StoryMode_anon2 {
    int32_t __cls;
    int32_t difficulty;
} StoryMode_anon2;


void StoryMode_anon2___init(StoryMode_anon2 *self);
StoryMode_anon2 *StoryMode_anon2_new(int32_t j2c_cap_difficulty);
void StoryMode_anon2_onEpisodeClicked(StoryMode_anon2 *self, Episode * ep);
#endif
