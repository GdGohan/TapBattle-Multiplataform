/* j2c v4: ExtraModes (de ExtraModes.java) */
#ifndef J2C_EXTRAMODES_H
#define J2C_EXTRAMODES_H

typedef struct ExtraModes {
    int32_t __cls;
} ExtraModes;

extern int32_t ExtraModes_NONE;
extern int32_t ExtraModes_TOURNAMENT;
extern int32_t ExtraModes_MISSION100;
extern int32_t ExtraModes_EVENT;
extern bool ExtraModes_pauseGame;
extern bool ExtraModes_cancelled;
extern int32_t ExtraModes_mode;
extern int32_t ExtraModes_fights;
extern int32_t ExtraModes_forcedPlayer;
extern bool ExtraModes_started;
extern int32_t * ExtraModes_opponents;
extern int32_t * ExtraModes_backs;
extern int32_t ExtraModes_playerChar;
extern int32_t ExtraModes_difficulty;
extern bool ExtraModes_cleared;
extern Event * ExtraModes_currentEvent;
extern int32_t ExtraModes_tRounds;
extern int32_t ExtraModes_tSize;
extern int32_t ExtraModes_playerSlot;
extern int32_t * ExtraModes_slots;
extern int32_t * * ExtraModes_aiWin;
extern bool ExtraModes_cfgLoaded;
extern bool ExtraModes_cfgUse;
extern int32_t * ExtraModes_cfgTournamentSize;
extern int32_t ExtraModes_cfgMissionFights;
extern bool ExtraModes_cfgIntroShown;
extern Random * ExtraModes_rnd;
extern Dialog * ExtraModes_dialog;
extern MediaPlayer * ExtraModes_introPlayer;
extern Runnable * ExtraModes_backAction;
<<<<<<< HEAD
=======
extern Bitmap * ExtraModes_menuPicture;
>>>>>>> deec5fe (commit)
extern J2CList * ExtraModes_slides;
extern int32_t ExtraModes_slideIdx;
extern Runnable * ExtraModes_slideTimer;
extern Handler * ExtraModes_uiHandler;
extern const char * ExtraModes_introCharacter;
extern const char * ExtraModes_introName;
extern const char * ExtraModes_introSide;

void ExtraModes___init(ExtraModes *self);
ExtraModes *ExtraModes_new(void);
const char * ExtraModes_tr(const char * pt, const char * en);
J2CList * ExtraModes_readLines(const char * path);
void ExtraModes_writeText(const char * path, const char * text);
int32_t ExtraModes_toInt(const char * v, int32_t def);
bool ExtraModes_isComment(const char * l);
void ExtraModes_loadConfig(void);
bool ExtraModes_enabled(void);
void ExtraModes_reset(void);
void ExtraModes_ui(Runnable * r);
int32_t ExtraModes_dp(Context * c, float v);
void ExtraModes_closeDialog(void);
void ExtraModes_done(void);
void ExtraModes_cancel(void);
Dialog * ExtraModes_newDialog(Context * ctx);
void ExtraModes_onBack(void);
Bitmap * ExtraModes_loadBitmap(const char * path);
FrameLayout * ExtraModes_newRoot__0(Context * ctx, const char * bgPath);
FrameLayout * ExtraModes_newRoot__1(Context * ctx);
TextView * ExtraModes_label(Context * ctx, const char * t, float sp, int32_t color, bool bold);
TextView * ExtraModes_button(Context * ctx, const char * t, Runnable * action);
LayoutParams * ExtraModes_lp(Context * ctx, int32_t wDp, int32_t topDp);
void ExtraModes_setContent(Context * ctx, View * content);
View * ExtraModes_menuLayout(Context * ctx, const char * title, J2CList * buttons);
void ExtraModes_showModeMenu(void);
<<<<<<< HEAD
void ExtraModes_buildModeMenu(void);
int64_t ExtraModes_parseDate(const char * v, bool endOfDay);
=======
const char * ExtraModes_cameraText(void);
const char * ExtraModes_vrText(void);
void ExtraModes_buildModeMenu(void);
int64_t ExtraModes_parseDate(const char * v, bool endOfDay);
bool ExtraModes_charExists(int32_t c);
bool ExtraModes_eventAvailable(Event * e);
>>>>>>> deec5fe (commit)
int32_t * ExtraModes_parseList(const char * v, int32_t * avail);
J2CList * ExtraModes_loadEvents(void);
bool ExtraModes_eventDone(const char * id);
void ExtraModes_markEventDone(const char * id);
void ExtraModes_buildEventMenu(void);
void ExtraModes_begin(int32_t player, int32_t diff, int32_t * avail);
void ExtraModes_buildTournament(int32_t * avail);
void ExtraModes_buildMission(int32_t * avail);
void ExtraModes_buildEvent(int32_t * avail);
int32_t ExtraModes_getCpu(int32_t stage);
int32_t ExtraModes_getBack(int32_t stage);
int32_t ExtraModes_cpuLevel(int32_t stage, int32_t base);
int32_t ExtraModes_cardLevel(int32_t stage, int32_t base);
int32_t ExtraModes_missionBest(void);
void ExtraModes_onFightStart(int32_t stage);
void ExtraModes_onModeCleared(void);
void ExtraModes_showFightCard(int32_t stage);
void ExtraModes_buildFightCard(int32_t stage);
bool ExtraModes_showIntro(void);
void ExtraModes_startIntroMusic(const char * path);
void ExtraModes_endIntro(void);
void ExtraModes_nextSlide(void);
void ExtraModes_showSlide(void);
<<<<<<< HEAD
=======
void ExtraModes_addCameraButtons(Context * ctx, J2CList * b);
>>>>>>> deec5fe (commit)
void ExtraModes__clinit(void);
#endif
