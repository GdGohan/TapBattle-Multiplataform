/* j2c v4: TCB (de TCB.java) */
#ifndef J2C_TCB_H
#define J2C_TCB_H

typedef struct TCB {
    int32_t __cls;
    int32_t * _work;
    bool act;
    int32_t iHitCount;
    int32_t iHitFlag;
    int32_t iHitStop;
    int32_t lp;
    int32_t md;
    TCB * mother;
    TCB * next;
    ObjReq * obj;
    int32_t prio;
    TCB * ptr;
    int32_t skip;
    int32_t wFlag;
} TCB;


void TCB___init(TCB *self);
TCB *TCB_new(void);
const char * TCB_toString(TCB *self);
#endif
