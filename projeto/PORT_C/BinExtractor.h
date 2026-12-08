/* j2c v4: BinExtractor (de BinExtractor.java) */
#ifndef J2C_BINEXTRACTOR_H
#define J2C_BINEXTRACTOR_H

typedef struct BinExtractor {
    int32_t __cls;
} BinExtractor;

extern const char * * BinExtractor_SKIP_HDATS;
extern const char * * BinExtractor_HEX_TABLE;

void BinExtractor___init(BinExtractor *self);
BinExtractor *BinExtractor_new(void);
void BinExtractor_process(const char * pacName, const char * fileName, int8_t * src, int32_t dataPos, int32_t dataSize, int32_t cnvType, File * outDir);
bool BinExtractor_roundTrips(const char * text, int8_t * data);
const char * BinExtractor_buildText(int8_t * data, int32_t count, int32_t * offsets, int32_t * cols, int32_t * rows, int32_t pastaFixa, const char * name, bool rawOnly);
bool BinExtractor_isSkipped(const char * pacName, int32_t hdat);
void BinExtractor_writeVerifiedBlock(BufferedWriter * w, int8_t * data, int32_t pasta, int32_t hdat, int32_t xsize, int32_t ysize, int32_t size);
bool BinExtractor_writeFormatted(BufferedWriter * w, int8_t * data, int32_t pasta, int32_t hdat, int32_t xsize, int32_t ysize);
void BinExtractor_writeRaw(BufferedWriter * w, int8_t * data, int32_t xsize);
void BinExtractor_writeText(BufferedWriter * w, int8_t * data, int32_t ysize);
const char * BinExtractor_quoteText(int8_t * chunk);
Charset * BinExtractor_shiftJis(void);
const char * BinExtractor_decodeExact(int8_t * chunk, Charset * cs);
const char * BinExtractor_escapeText(const char * s);
void BinExtractor__clinit(void);
#endif
