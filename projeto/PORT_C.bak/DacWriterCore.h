/* j2c v4: DacWriterCore (de DacWriterCore.java) */
#ifndef J2C_DACWRITERCORE_H
#define J2C_DACWRITERCORE_H

typedef struct DacWriterCore {
    int32_t __cls;
    AnoInstance * * anos;
} DacWriterCore;


void DacWriterCore___init(DacWriterCore *self, AnoInstance * * anos);
DacWriterCore *DacWriterCore_new(AnoInstance * * anos);
bool DacWriterCore_hitNeedsFull(HitData * h);
void DacWriterCore_writeExpandable(BinWriter * w, int32_t v, const char * what);
int8_t * DacWriterCore_buildMpt(DacWriterCore *self, MptInstance * mpt, int32_t anoIndex);
int8_t * DacWriterCore_buildAno(DacWriterCore *self, AnoInstance * ano);
int8_t * DacWriterCore_build(DacWriterCore *self);
#endif
