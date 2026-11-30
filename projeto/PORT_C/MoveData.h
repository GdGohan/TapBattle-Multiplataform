/* j2c v4: MoveData (de MptInstance.java) */
#ifndef J2C_MOVEDATA_H
#define J2C_MOVEDATA_H

typedef struct MoveData {
    int32_t __cls;
    bool hasXSpeed;
    bool hasYSpeed;
    bool hasXAccel;
    bool hasYAccel;
    int32_t xSpeed;
    int32_t ySpeed;
    int32_t xAccel;
    int32_t yAccel;
} MoveData;


void MoveData___init(MoveData *self);
MoveData *MoveData_new(void);
bool MoveData_hasAny(MoveData *self);
#endif
