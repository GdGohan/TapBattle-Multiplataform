/* j2c v4: StoryBattle (de StoryBattle.java) */
#ifndef J2C_STORYBATTLE_H
#define J2C_STORYBATTLE_H

typedef struct StoryBattle {
    int32_t __cls;
} StoryBattle;

extern bool StoryBattle_armed;
extern int32_t StoryBattle_TIME;
extern int32_t StoryBattle_LIFE;
extern int32_t StoryBattle_HIT;
extern int32_t StoryBattle_GE;
extern int32_t StoryBattle_LE;
extern int32_t StoryBattle_GT;
extern int32_t StoryBattle_LT;
extern J2CList * StoryBattle_trigs;
extern Pattern * StoryBattle_COND;
extern int32_t * StoryBattle_startLife;
extern int32_t * StoryBattle_hits;
extern int32_t * StoryBattle_lastCombo;
extern int32_t StoryBattle_timerStart;

void StoryBattle___init(StoryBattle *self);
StoryBattle *StoryBattle_new(void);
Trig * StoryBattle_parse(const char * raw);
bool StoryBattle_cmp(int32_t a, int32_t op, int32_t b);
void StoryBattle_arm(void);
void StoryBattle_disarm(void);
void StoryBattle_roundStart(int32_t * life, int32_t * combo, int32_t timer);
bool StoryBattle_tick(int32_t * life, int32_t * combo, int32_t timer, int32_t playerNo);
void StoryBattle__clinit(void);
#endif
