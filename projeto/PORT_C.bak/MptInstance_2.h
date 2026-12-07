/* j2c v4: MptInstance (de MptInstance.java) */
#ifndef J2C_MPTINSTANCE_2_H
#define J2C_MPTINSTANCE_2_H

typedef struct MptInstance_2 {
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
    MoveData_2 * move;
    J2CList * hits;
    OptData_2 * opt;
    RazData_2 * raz;
} MptInstance_2;


void MptInstance_2___init(MptInstance_2 *self, AnoInstance * parent, int32_t index);
MptInstance_2 *MptInstance_2_new(AnoInstance * parent, int32_t index);
void MptInstance_2_setTime(MptInstance_2 *self, int32_t t);
void MptInstance_2_setImg(MptInstance_2 *self, int32_t img);
void MptInstance_2_setMid(MptInstance_2 *self, int32_t x, int32_t y);
void MptInstance_2_setWactFlag(MptInstance_2 *self, int32_t flag);
void MptInstance_2_setSe(MptInstance_2 *self, int32_t v);
void MptInstance_2_setMoveXSpeed(MptInstance_2 *self, int32_t v);
void MptInstance_2_setMoveYSpeed(MptInstance_2 *self, int32_t v);
void MptInstance_2_setMoveXAccel(MptInstance_2 *self, int32_t v);
void MptInstance_2_setMoveYAccel(MptInstance_2 *self, int32_t v);
void MptInstance_2_addHit(MptInstance_2 *self, int32_t flagBase, int32_t x, int32_t y, int32_t w, int32_t h, bool forceFull);
void MptInstance_2_setOpt(MptInstance_2 *self, int32_t flag, int32_t b0, int32_t b1, int32_t b2, int32_t b3);
void MptInstance_2_setRaz(MptInstance_2 *self, int32_t rot, int32_t alpha, int32_t xzoom, int32_t yzoom);
#endif
