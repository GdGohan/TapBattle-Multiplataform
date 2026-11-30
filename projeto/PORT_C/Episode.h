/* j2c v4: Episode (de StoryMenuModels.java) */
#ifndef J2C_EPISODE_H
#define J2C_EPISODE_H

typedef struct Episode {
    int32_t __cls;
    const char * id;
    const char * name;
    const char * image;
    int32_t storyStart;
    int32_t storyEnd;
    int32_t boss;
    int32_t dialogs;
    int32_t iStageMax;
    float playerSynchro;
    float cpuSynchro;
} Episode;


void Episode___init(Episode *self);
Episode *Episode_new(void);
#endif
