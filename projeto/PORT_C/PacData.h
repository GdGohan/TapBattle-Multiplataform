/* j2c v4: PacData (de XMLBattleAnimationEngine.java) */
#ifndef J2C_PACDATA_H
#define J2C_PACDATA_H

typedef struct PacData {
    int32_t __cls;
    J2CList * images;
    int8_t * cnv;
    int8_t * dac;
    bool isChar;
    J2CList * dumpSprites;
} PacData;


void PacData___init(PacData *self);
PacData *PacData_new(void);
#endif
