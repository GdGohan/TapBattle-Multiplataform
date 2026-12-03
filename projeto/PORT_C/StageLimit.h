/* j2c v4: StageLimit (de StageLimit.java) */
#ifndef J2C_STAGELIMIT_H
#define J2C_STAGELIMIT_H

typedef struct StageLimit {
    int32_t __cls;
} StageLimit;

extern bool StageLimit_armed;
extern int32_t StageLimit_STAGE_END;
extern int32_t StageLimit_STAGE_CENTER;
extern int32_t StageLimit_baseMin;
extern int32_t StageLimit_baseMax;
extern bool * StageLimit_prevWall;
extern J2CList * StageLimit_all;
extern J2CList * StageLimit_active;
extern int64_t StageLimit_stamp;
extern int32_t * StageLimit_prev;
extern int32_t * StageLimit_maxLife;
extern Pattern * StageLimit_KV;

void StageLimit___init(StageLimit *self);
StageLimit *StageLimit_new(void);
void StageLimit_load(void);
void StageLimit_roundStart(int32_t backNo, int32_t * life);
void StageLimit_disarm(void);
void StageLimit_applyLimits(void);
bool StageLimit_limited(Wall * w, bool left);
Wall * StageLimit_tick(int32_t * life, int32_t * playerX, int32_t backX, int32_t baseX, bool * damageWall);
void StageLimit__clinit(void);
#endif
