/* j2c v4: BinWriter (de DacWriterCore.java) */
#ifndef J2C_BINWRITER_H
#define J2C_BINWRITER_H

typedef struct BinWriter {
    int32_t __cls;
    int8_t * buf;
    int32_t pos;
} BinWriter;


void BinWriter___init(BinWriter *self);
BinWriter *BinWriter_new(void);
void BinWriter_grow(BinWriter *self, int32_t extra);
void BinWriter_writeByte(BinWriter *self, int32_t v);
void BinWriter_writeShortLE(BinWriter *self, int32_t v);
void BinWriter_writeIntLE(BinWriter *self, int32_t v);
void BinWriter_writeBytes(BinWriter *self, int8_t * arr);
void BinWriter_patchShortLE(BinWriter *self, int32_t offset, int32_t v);
int32_t BinWriter_position(BinWriter *self);
int8_t * BinWriter_toByteArray(BinWriter *self);
#endif
