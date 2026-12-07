/* j2c v4: BinWriter (de DacWriterCore.java) */
#ifndef J2C_BINWRITER_2_H
#define J2C_BINWRITER_2_H

typedef struct BinWriter_2 {
    int32_t __cls;
    int8_t * buf;
    int32_t pos;
} BinWriter_2;


void BinWriter_2___init(BinWriter_2 *self);
BinWriter_2 *BinWriter_2_new(void);
void BinWriter_2_grow(BinWriter_2 *self, int32_t extra);
void BinWriter_2_writeByte(BinWriter_2 *self, int32_t v);
void BinWriter_2_writeShortLE(BinWriter_2 *self, int32_t v);
void BinWriter_2_writeIntLE(BinWriter_2 *self, int32_t v);
void BinWriter_2_writeBytes(BinWriter_2 *self, int8_t * arr);
void BinWriter_2_patchShortLE(BinWriter_2 *self, int32_t offset, int32_t v);
int32_t BinWriter_2_position(BinWriter_2 *self);
int8_t * BinWriter_2_toByteArray(BinWriter_2 *self);
#endif
