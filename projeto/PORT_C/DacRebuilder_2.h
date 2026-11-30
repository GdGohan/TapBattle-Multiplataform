/* j2c v4: DacRebuilder (de DacRebuilder.java) */
#ifndef J2C_DACREBUILDER_2_H
#define J2C_DACREBUILDER_2_H

typedef struct DacRebuilder_2 {
    int32_t __cls;
    AnoInstance * * anos;
} DacRebuilder_2;


void DacRebuilder_2___init(DacRebuilder_2 *self, int32_t anoCount);
DacRebuilder_2 *DacRebuilder_2_new(int32_t anoCount);
AnoInstance * DacRebuilder_2_getAno(DacRebuilder_2 *self, int32_t idx);
int8_t * DacRebuilder_2_build(DacRebuilder_2 *self);
int32_t DacRebuilder_2_getAnoCount(DacRebuilder_2 *self);
#endif
