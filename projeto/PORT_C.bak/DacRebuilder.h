/* j2c v4: DacRebuilder (de DacRebuilder.java) */
#ifndef J2C_DACREBUILDER_H
#define J2C_DACREBUILDER_H

typedef struct DacRebuilder {
    int32_t __cls;
    AnoInstance * * anos;
} DacRebuilder;


void DacRebuilder___init(DacRebuilder *self, int32_t anoCount);
DacRebuilder *DacRebuilder_new(int32_t anoCount);
AnoInstance * DacRebuilder_getAno(DacRebuilder *self, int32_t idx);
int8_t * DacRebuilder_build(DacRebuilder *self);
int32_t DacRebuilder_getAnoCount(DacRebuilder *self);
#endif
