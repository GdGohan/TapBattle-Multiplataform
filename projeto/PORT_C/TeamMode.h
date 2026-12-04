/* j2c v4: TeamMode (de TeamMode.java) */
#ifndef J2C_TEAMMODE_H
#define J2C_TEAMMODE_H

typedef struct TeamMode {
    int32_t __cls;
} TeamMode;

extern int32_t TeamMode_MAX;
extern int64_t TeamMode_KO_DELAY_MS;
extern int64_t TeamMode_TAP_COOLDOWN_MS;
extern int32_t TeamMode_size;
extern int32_t * * TeamMode_roster;
extern int32_t * TeamMode_count;
extern int32_t * * TeamMode_hp;
extern int32_t * * TeamMode_syn;
extern int32_t * TeamMode_cur;
extern bool * TeamMode_koWait;
extern int64_t * TeamMode_koAt;
extern int64_t TeamMode_lastTap;
<<<<<<< HEAD
=======
extern bool TeamMode_swapKeyPrev;
>>>>>>> deec5fe (commit)
extern bool TeamMode_cfgLoaded;
extern int32_t TeamMode_iconX;
extern int32_t TeamMode_iconY;
extern int32_t TeamMode_iconW;
extern int32_t TeamMode_iconH;

void TeamMode___init(TeamMode *self);
TeamMode *TeamMode_new(void);
bool TeamMode_active(void);
void TeamMode_reset(void);
void TeamMode_resetPicks(void);
void TeamMode_loadConfig(void);
void TeamMode_showSizeMenu(void);
void TeamMode_buildSizeMenu(void);
void TeamMode_beginSelection(void);
bool TeamMode_pick(int32_t side, int32_t ch);
int32_t TeamMode_leader(int32_t side);
void TeamMode_toastPick(int32_t side);
J2CList * TeamMode_membersExcept(int32_t side, int32_t base);
void TeamMode_beforeLoad(void);
bool TeamMode_allowRoundEnd(void);
int32_t TeamMode_nextAlive(int32_t s);
bool TeamMode_switchTo(TCBManajer * tm, GlobalWork * gw, int32_t s, int32_t idx);
void TeamMode_tick(TCBManajer * tm, GlobalWork * gw);
void TeamMode_pollIconTap(TCBManajer * tm, GlobalWork * gw, int64_t now);
void TeamMode__clinit(void);
#endif
