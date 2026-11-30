/* j2c v4: MoveData (de MptInstance.java) */
#ifndef J2C_MOVEDATA_2_H
#define J2C_MOVEDATA_2_H

typedef struct MoveData_2 {
    int32_t __cls;
    bool hasXSpeed;
    bool hasYSpeed;
    bool hasXAccel;
    bool hasYAccel;
    int32_t xSpeed;
    int32_t ySpeed;
    int32_t xAccel;
    int32_t yAccel;
} MoveData_2;


void MoveData_2___init(MoveData_2 *self);
MoveData_2 *MoveData_2_new(void);
bool MoveData_2_hasAny(MoveData_2 *self);
#endif
