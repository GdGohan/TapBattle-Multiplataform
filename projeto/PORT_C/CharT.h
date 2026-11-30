/* j2c v4: CharT (de CharT.java) */
#ifndef J2C_CHART_H
#define J2C_CHART_H

typedef struct CharT {
    int32_t __cls;
} CharT;

extern bool CharT_check;
extern bool CharT_z;
extern float CharT_synchrospeed;
extern int32_t CharT_iPlayerNoT;
extern const char * CharT_iPlayerSubT;
extern Pattern * CharT_KV;
extern J2CList * CharT_trules;
extern J2CList * CharT_subFolders;
extern int64_t CharT_trulesStamp;
extern TRule * * CharT_pend;
extern bool * CharT_pendSeen;

void CharT___init(CharT *self);
CharT *CharT_new(void);
void CharT_onCreate(CharT *self, Bundle * savedInstanceState);
const char * CharT_normSub(const char * v);
bool CharT_isSubFolder(const char * firstSegmentLower);
void CharT_refreshRules(void);
J2CList * CharT_formNodesFor(int32_t base);
J2CList * CharT_formsFor(int32_t base);
bool CharT_Back(int32_t i, int32_t i2, bool isDec);
void CharT_resetPending(void);
int32_t CharT_pollAfterAno(int32_t slot);
bool CharT_initT(int32_t i);
const char * CharT_getLineSplit(const char * line, const char * str, const char * str2);
const char * CharT_checkT(const char * line);
int32_t CharT_getMaxTChar(Context * context);
GameData * * CharT_InitTransformations(GlobalWork * var1);
void CharT_saveLogToFile(const char * message, bool z, Context * context);
void CharT_logAllIntValues(TCBManajer * tcbmanajer2, Context * context);
void CharT__clinit(void);
#endif
