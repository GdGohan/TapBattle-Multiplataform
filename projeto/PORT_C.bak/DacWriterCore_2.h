/* j2c v4: DacWriterCore (de DacWriterCore.java) */
#ifndef J2C_DACWRITERCORE_2_H
#define J2C_DACWRITERCORE_2_H

typedef struct DacWriterCore_2 {
    int32_t __cls;
    AnoInstance * * anos;
} DacWriterCore_2;


void DacWriterCore_2___init(DacWriterCore_2 *self, AnoInstance * * anos);
DacWriterCore_2 *DacWriterCore_2_new(AnoInstance * * anos);
bool DacWriterCore_2_hitNeedsFull(HitData * h);
int8_t * DacWriterCore_2_buildMpt(DacWriterCore_2 *self, MptInstance * mpt, int32_t anoIndex);
int8_t * DacWriterCore_2_buildAno(DacWriterCore_2 *self, AnoInstance * ano);
int8_t * DacWriterCore_2_build(DacWriterCore_2 *self);
#endif
