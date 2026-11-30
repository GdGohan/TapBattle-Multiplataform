/* j2c v4: BufReader (de DacExtractor.java) */
#ifndef J2C_BUFREADER_H
#define J2C_BUFREADER_H

typedef struct BufReader {
    int32_t __cls;
    int32_t markPos;
    int8_t * scratch;
    int8_t * buf;
    int32_t count;
    int32_t pos;
} BufReader;


void BufReader___init__0(BufReader *self);
BufReader *BufReader_new__0(void);
void BufReader___init__1(BufReader *self, int8_t * data);
BufReader *BufReader_new__1(int8_t * data);
int32_t BufReader_readIntLE(BufReader *self);
const char * BufReader_readString(BufReader *self, int32_t len, const char * enc);
void BufReader_setWindow(BufReader *self, BufReader * src, int32_t offset, int32_t length);
int32_t BufReader_available(BufReader *self);
int16_t BufReader_readShortLE(BufReader *self);
void BufReader_setBuffer(BufReader *self, int8_t * data, int32_t ignored1, int32_t len);
void BufReader_close(BufReader *self);
int64_t BufReader_getFilePointer(BufReader *self);
int64_t BufReader_length(BufReader *self);
void BufReader_mark(BufReader *self, int32_t readlimit);
bool BufReader_markSupported(BufReader *self);
int32_t BufReader_readUnsignedByte(BufReader *self);
int32_t BufReader_read__0(BufReader *self);
int32_t BufReader_read__1(BufReader *self, int8_t * bArr, int32_t off, int32_t len);
int8_t BufReader_readSByte(BufReader *self);
int32_t BufReader_readIntBE(BufReader *self);
int16_t BufReader_readShortBE(BufReader *self);
void BufReader_reset(BufReader *self);
void BufReader_seek(BufReader *self, int64_t j);
int64_t BufReader_skip(BufReader *self, int64_t n);
int32_t BufReader_skipBytes(BufReader *self, int32_t n);
void BufReader_writeTo(BufReader *self, OutputStream * out);
#endif
