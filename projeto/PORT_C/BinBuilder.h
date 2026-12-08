/* j2c v4: BinBuilder (de BinBuilder.java) */
#ifndef J2C_BINBUILDER_H
#define J2C_BINBUILDER_H

typedef struct BinBuilder {
    int32_t __cls;
} BinBuilder;

extern const char * BinBuilder_QUOTED_TEXT;

void BinBuilder___init(BinBuilder *self);
BinBuilder *BinBuilder_new(void);
int8_t * BinBuilder_build__0(File * txtFile);
int8_t * BinBuilder_build__1(File * txtFile, ErrorReporter * reporter);
int8_t * BinBuilder_build__2(const char * content);
int8_t * BinBuilder_build__3(const char * content, ErrorReporter * reporter);
const char * BinBuilder_readFileToString(const char * path);
const char * BinBuilder_readText(const char * path);
int8_t * BinBuilder_buildHdatBlock(const char * hdatBlock, int32_t xsize, int32_t ysize);
int8_t * BinBuilder_buildInnerBlock(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter);
void BinBuilder_writeShortLE(ByteArrayOutputStream * os, int32_t v);
void BinBuilder_writeIntLE(ByteArrayOutputStream * os, int32_t v);
void BinBuilder_writeShortBE(ByteArrayOutputStream * os, int32_t v);
const char * BinBuilder_unescapeText(const char * s);
int8_t * BinBuilder_encodeText(const char * s, Charset * cs);
bool BinBuilder_isHex(uint16_t c);
const char * BinBuilder_getBalancedBlock(const char * text, const char * startMarker);
int64_t BinBuilder_extractVal(const char * src, const char * regex);
void BinBuilder__clinit(void);
#endif
