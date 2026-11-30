/* j2c v4: HitData (de MptInstance.java) */
#ifndef J2C_HITDATA_H
#define J2C_HITDATA_H

typedef struct HitData {
    int32_t __cls;
    int32_t flagBase;
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
    bool forceFull;
} HitData;


void HitData___init(HitData *self);
HitData *HitData_new(void);
#endif
