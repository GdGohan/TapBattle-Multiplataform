/* j2c v4: DacWriterCore_anon1 (de DacWriterCore.java) */
#ifndef J2C_DACWRITERCORE_ANON1_H
#define J2C_DACWRITERCORE_ANON1_H

typedef struct DacWriterCore_anon1 {
    int32_t __cls;
    DacWriterCore *j2c_outer;
    BinWriter * w;
} DacWriterCore_anon1;


void DacWriterCore_anon1___init(DacWriterCore_anon1 *self);
DacWriterCore_anon1 *DacWriterCore_anon1_new(DacWriterCore *j2c_outer, BinWriter * j2c_cap_w);
void DacWriterCore_anon1_writeByte(DacWriterCore_anon1 *self, int32_t v);
void DacWriterCore_anon1_writeShortLE(DacWriterCore_anon1 *self, int32_t v);
#endif
