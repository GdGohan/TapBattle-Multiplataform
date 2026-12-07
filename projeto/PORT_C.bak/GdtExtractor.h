/* j2c v4: GdtExtractor (de GdtExtractor.java) */
#ifndef J2C_GDTEXTRACTOR_H
#define J2C_GDTEXTRACTOR_H

typedef struct GdtExtractor {
    int32_t __cls;
} GdtExtractor;


void GdtExtractor___init(GdtExtractor *self);
GdtExtractor *GdtExtractor_new(void);
void GdtExtractor_process(const char * pacName, const char * index, int8_t * src, int32_t dataPos, int32_t dataSize, File * outDir);
const char * GdtExtractor_extractGdtStream(int8_t * data);
int32_t GdtExtractor_readU16LE(int8_t * b, int32_t p);
const char * GdtExtractor_decodeSJIS(int8_t * data, int32_t pos, int32_t len);
int32_t GdtExtractor_detectSJISString(int8_t * data, int32_t pos);
const char * GdtExtractor_escape(const char * s);
#endif
