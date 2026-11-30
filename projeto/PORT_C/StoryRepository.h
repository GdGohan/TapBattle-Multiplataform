/* j2c v4: StoryRepository (de StoryRepository.java) */
#ifndef J2C_STORYREPOSITORY_H
#define J2C_STORYREPOSITORY_H

typedef struct StoryRepository {
    int32_t __cls;
} StoryRepository;

extern J2CMap * StoryRepository_data;

void StoryRepository___init(StoryRepository *self);
StoryRepository *StoryRepository_new(void);
void StoryRepository_loadMenu(void);
void StoryRepository__clinit(void);
#endif
