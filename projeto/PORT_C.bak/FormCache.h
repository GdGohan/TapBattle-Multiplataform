/* j2c v4: FormCache (de FormCache.java) */
#ifndef J2C_FORMCACHE_H
#define J2C_FORMCACHE_H

typedef struct FormCache {
    int32_t __cls;
} FormCache;

extern J2CMap * FormCache_map;
extern const char * * FormCache_curSub;
extern int32_t * FormCache_curCh;
extern bool FormCache_ready;
extern J2CList * FormCache_pend;
extern int32_t FormCache_pendPos;

void FormCache___init(FormCache *self);
FormCache *FormCache_new(void);
const char * FormCache_key(int32_t slot, int32_t ch, const char * sub);
bool FormCache_isReady(void);
bool FormCache_has__0(int32_t slot, int32_t ch);
bool FormCache_has__1(int32_t slot, int32_t ch, const char * sub);
GameData * FormCache_get__0(int32_t slot, int32_t ch);
GameData * FormCache_get__1(int32_t slot, int32_t ch, const char * sub);
const char * FormCache_m_curSub(int32_t slot);
void FormCache_setCurSub(int32_t slot, const char * sub);
int32_t FormCache_curChar(int32_t slot);
void FormCache_setCurChar(int32_t slot, int32_t ch);
void FormCache_swapCurSub(void);
void FormCache_remember__0(int32_t slot, int32_t ch, GameData * gd);
void FormCache_remember__1(int32_t slot, int32_t ch, const char * sub, GameData * gd);
void FormCache_clear(GlobalWork * gw);
void FormCache_rebuild(GlobalWork * gw, TCBManajer * t, int32_t p1, int32_t p2);
void FormCache_beginRebuild(GlobalWork * gw, TCBManajer * t, int32_t p1, int32_t p2);
void FormCache_addPending(int32_t slot, int32_t base);
bool FormCache_stepRebuild(GlobalWork * gw, TCBManajer * t);
void FormCache_loadOne(GlobalWork * gw, TCBManajer * t, int32_t slot, Form * form);
void FormCache_load(GlobalWork * gw, TCBManajer * t, int32_t slot, int32_t base);
J2CList * FormCache_closure(int32_t base, J2CList * edges);
void FormCache__clinit(void);
#endif
