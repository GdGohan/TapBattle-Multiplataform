/* j2c v4: PreBattle (de PreBattle.java) */
#ifndef J2C_PREBATTLE_H
#define J2C_PREBATTLE_H

typedef struct PreBattle {
    int32_t __cls;
} PreBattle;

extern int32_t PreBattle_stage;
extern bool PreBattle_backPaletteDone;
extern const char * PreBattle_bgm;
extern const char * * PreBattle_steps;
extern int32_t PreBattle_stepIndex;
extern int32_t PreBattle_K_STAGE;
extern int32_t PreBattle_K_PALETTE;
extern int32_t PreBattle_K_MUSIC;

void PreBattle___init(PreBattle *self);
PreBattle *PreBattle_new(void);
bool PreBattle_wantsStageMenu(void);
bool PreBattle_wantsMusicMenu(void);
void PreBattle_reset(void);
const char * PreBattle_takeBgm(void);
bool PreBattle_fileHasPrefix(File * f, const char * prefix);
void PreBattle_run(GlobalWork * gw);
void PreBattle_pickMusic(Context * ctx);
void PreBattle__clinit(void);
#endif
