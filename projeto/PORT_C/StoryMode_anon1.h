/* j2c v4: StoryMode_anon1 (de StoryMode.java) */
#ifndef J2C_STORYMODE_ANON1_H
#define J2C_STORYMODE_ANON1_H

typedef struct StoryMode_anon1 {
    int32_t __cls;
    int32_t charId;
    int32_t difficulty;
    Handler * handler;
} StoryMode_anon1;


void StoryMode_anon1___init(StoryMode_anon1 *self);
StoryMode_anon1 *StoryMode_anon1_new(int32_t j2c_cap_charId, int32_t j2c_cap_difficulty, Handler * j2c_cap_handler);
void StoryMode_anon1_run(StoryMode_anon1 *self);
#endif
