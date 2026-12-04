/* j2c v4: ComboEngine (de ComboEngine.java) */
#ifndef J2C_COMBOENGINE_H
#define J2C_COMBOENGINE_H

typedef struct ComboEngine {
    int32_t __cls;
} ComboEngine;

extern int32_t ComboEngine_DIR_F;
extern int32_t ComboEngine_DIR_B;
extern int32_t ComboEngine_DIR_U;
extern int32_t ComboEngine_DIR_D;
extern J2CMap * ComboEngine_BUTTONS;
extern int32_t ComboEngine_allButtons;
extern int32_t ComboEngine_defWindow;
extern int32_t ComboEngine_defLead;
extern bool ComboEngine_debugInput;
extern J2CMap * ComboEngine_CACHE;
extern bool ComboEngine_loadedButtons;
extern bool ComboEngine_parseNoGlobals;
extern int32_t ComboEngine_overridden;
extern int32_t ComboEngine_MAXEV;
extern int32_t * * ComboEngine_evFrame;
extern int32_t * * ComboEngine_evDir;
extern int32_t * * ComboEngine_evPressed;
extern bool * * ComboEngine_evChg;
extern int32_t * ComboEngine_count;
extern int32_t * ComboEngine_head;
extern int32_t * ComboEngine_frame;
extern int32_t * ComboEngine_prevDir;
extern int32_t * ComboEngine_prevBtn;
extern int32_t * ComboEngine_prevKey;
extern int32_t ComboEngine_DIRBITS;
extern int32_t * ComboEngine_pending;
extern int32_t * ComboEngine_cooldown;
extern int32_t ComboEngine_startState;

void ComboEngine___init(ComboEngine *self);
ComboEngine *ComboEngine_new(void);
void ComboEngine_reload(void);
void ComboEngine_loadButtons(Context * ctx);
J2CList * ComboEngine_readLines(File * f);
const char * ComboEngine_stripComment(const char * s);
void ComboEngine_preload(Context * ctx, int32_t p1, int32_t p2);
J2CList * ComboEngine_forChar(Context * ctx, int32_t charId);
void ComboEngine_parse(File * f, J2CList * out, bool charFile);
void ComboEngine_finish(Combo * c, J2CList * out);
int32_t * ComboEngine_parseRanges(const char * v);
Token * * ComboEngine_parseSeq(const char * v);
int32_t ComboEngine_dirMask(int32_t key, bool facingLeft);
void ComboEngine_record(int32_t p, int32_t key, bool facingLeft);
const char * ComboEngine_buttonNames(int32_t mask);
int32_t ComboEngine_evIndex(int32_t p, int32_t back);
bool ComboEngine_tokenMatches(Token * t, int32_t p, int32_t i);
bool ComboEngine_matchSeq(Combo * c, int32_t p);
bool ComboEngine_tryStart(TCBManajer * t, GlobalWork * gw, int32_t p, bool cancelCtx);
bool ComboEngine_inRanges(int32_t * r, int32_t v);
int32_t ComboEngine_takeAno(int32_t p);
void ComboEngine__clinit(void);
#endif
