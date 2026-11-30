/* j2c v4: BinBuilder (de BinBuilder.java) */
#ifndef J2C_BINBUILDER_2_H
#define J2C_BINBUILDER_2_H

typedef struct BinBuilder_2 {
    int32_t __cls;
} BinBuilder_2;

extern int32_t BinBuilder_2_IO_BUFFER;
extern Charset * BinBuilder_2_UTF8;
extern Pattern * BinBuilder_2_COUNT_PATTERN;
extern Pattern * BinBuilder_2_COL_PATTERN;
extern Pattern * BinBuilder_2_ROW_PATTERN;
extern Pattern * BinBuilder_2_TXT_PATTERN;
extern Pattern * BinBuilder_2_RAW_PATTERN;
extern Pattern * BinBuilder_2_SOUND_PATTERN;
extern Pattern * BinBuilder_2_INIT_CHAR_PATTERN;
extern Pattern * BinBuilder_2_SIMPLE_BYTE_PATTERN;
extern Pattern * BinBuilder_2_BACKGROUND_PATTERN;

void BinBuilder_2___init(BinBuilder_2 *self);
BinBuilder_2 *BinBuilder_2_new(void);
int8_t * BinBuilder_2_build__0(File * txtFile);
int8_t * BinBuilder_2_build__1(const char * content);
int8_t * BinBuilder_2_buildInnerBlock(const char * block);
int32_t BinBuilder_2_extractInt(const char * src, Pattern * p);
const char * BinBuilder_2_unescape(const char * s);
const char * BinBuilder_2_getBalancedBlock(const char * text, const char * key);
const char * BinBuilder_2_readFastText(File * f);
void BinBuilder_2_writeShortLE(OutputStream * os, int32_t v);
void BinBuilder_2_writeShortBE(OutputStream * os, int32_t v);
void BinBuilder_2_writeIntLE(OutputStream * os, int32_t v);
void BinBuilder_2__clinit(void);
#endif
