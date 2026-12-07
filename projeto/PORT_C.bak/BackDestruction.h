/* j2c v4: BackDestruction (de BackDestruction.java) */
#ifndef J2C_BACKDESTRUCTION_H
#define J2C_BACKDESTRUCTION_H

typedef struct BackDestruction {
    int32_t __cls;
    GlobalWork * globalWork;
} BackDestruction;

extern Context * BackDestruction_context;
extern int32_t BackDestruction_iBackNoD;
extern int32_t BackDestruction_iBackNoD2;
extern int32_t BackDestruction_it;
extern J2CList * BackDestruction_rules;
extern int64_t BackDestruction_rulesStamp;

void BackDestruction___init(BackDestruction *self);
BackDestruction *BackDestruction_new(void);
void BackDestruction_onCreate(BackDestruction *self, Bundle * savedInstanceState);
void BackDestruction_refreshRules(Context * ctx);
void BackDestruction_Back(int32_t i, Context * context, int32_t i2);
void BackDestruction__clinit(void);
#endif
