/* j2c v4: HitData (de MptInstance.java) */
#ifndef J2C_HITDATA_2_H
#define J2C_HITDATA_2_H

typedef struct HitData_2 {
    int32_t __cls;
    int32_t flagBase;
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
    bool forceFull;
} HitData_2;


void HitData_2___init(HitData_2 *self);
HitData_2 *HitData_2_new(void);
#endif
