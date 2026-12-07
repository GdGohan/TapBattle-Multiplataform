/* j2c v4: Saga (de StoryMenuModels.java) */
#ifndef J2C_SAGA_H
#define J2C_SAGA_H

typedef struct Saga {
    int32_t __cls;
    const char * id;
    const char * name;
    const char * image;
    const char * bg;
    const char * frame;
    const char * mouthpack;
    const char * text;
    int32_t iStageMax;
    int32_t boss;
    int32_t dialogs;
    J2CList * episodes;
    float playerSynchro;
    float cpuSynchro;
} Saga;


void Saga___init(Saga *self);
Saga *Saga_new(void);
#endif
