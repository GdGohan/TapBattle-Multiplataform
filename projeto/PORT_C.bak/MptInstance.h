/* j2c v4: MptInstance (de MptInstance.java) */
#ifndef J2C_MPTINSTANCE_H
#define J2C_MPTINSTANCE_H

typedef struct MptInstance {
    int32_t __cls;
    AnoInstance * parent;
    int32_t index;
    bool used;
    bool hasTime;
    int32_t time;
    int32_t img;
    bool hasMid;
    int32_t midX;
    int32_t midY;
    bool hasWact;
    int32_t wactFlag;
    bool hasSe;
    int32_t se;
    MoveData * move;
    J2CList * hits;
    OptData * opt;
    RazData * raz;
} MptInstance;


void MptInstance___init(MptInstance *self, AnoInstance * parent, int32_t index);
MptInstance *MptInstance_new(AnoInstance * parent, int32_t index);
void MptInstance_setTime(MptInstance *self, int32_t t);
void MptInstance_setImg(MptInstance *self, int32_t img);
void MptInstance_setMid(MptInstance *self, int32_t x, int32_t y);
void MptInstance_setWactFlag(MptInstance *self, int32_t flag);
void MptInstance_setSe(MptInstance *self, int32_t v);
void MptInstance_setMoveXSpeed(MptInstance *self, int32_t v);
void MptInstance_setMoveYSpeed(MptInstance *self, int32_t v);
void MptInstance_setMoveXAccel(MptInstance *self, int32_t v);
void MptInstance_setMoveYAccel(MptInstance *self, int32_t v);
void MptInstance_addHit(MptInstance *self, int32_t flagBase, int32_t x, int32_t y, int32_t w, int32_t h, bool forceFull);
void MptInstance_setOpt(MptInstance *self, int32_t flag, int32_t b0, int32_t b1, int32_t b2, int32_t b3);
void MptInstance_setRaz(MptInstance *self, int32_t rot, int32_t alpha, int32_t xzoom, int32_t yzoom);
#endif
