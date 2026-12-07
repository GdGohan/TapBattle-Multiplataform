/* j2c v4: StoryMode_anon5 (de StoryMode.java) */
#ifndef J2C_STORYMODE_ANON5_H
#define J2C_STORYMODE_ANON5_H

typedef struct StoryMode_anon5 {
    int32_t __cls;
    Handler * handler;
    int32_t startIndex;
} StoryMode_anon5;


void StoryMode_anon5___init(StoryMode_anon5 *self);
StoryMode_anon5 *StoryMode_anon5_new(Handler * j2c_cap_handler, int32_t j2c_cap_startIndex);
void StoryMode_anon5_run(StoryMode_anon5 *self);
#endif
