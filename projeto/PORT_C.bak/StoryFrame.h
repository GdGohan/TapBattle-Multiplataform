/* j2c v4: StoryFrame (de StoryMode.java) */
#ifndef J2C_STORYFRAME_H
#define J2C_STORYFRAME_H

typedef struct StoryFrame {
    int32_t __cls;
    const char * frame;
    const char * charframe;
    const char * dialog;
    const char * dialogImage;
    const char * music;
    const char * musicloop;
    const char * pa;
    const char * paloop;
    const char * back;
    const char * player;
    const char * cpu;
    J2CList * triggers;
    int32_t dialogs;
    int32_t rounds;
    int32_t boss;
    bool triggerp;
    int32_t duration;
} StoryFrame;


void StoryFrame___init(StoryFrame *self);
StoryFrame *StoryFrame_new(void);
#endif
