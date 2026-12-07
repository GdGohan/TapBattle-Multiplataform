/* j2c v4: CnvExtractor (de CnvExtractor.java) */
#ifndef J2C_CNVEXTRACTOR_H
#define J2C_CNVEXTRACTOR_H

typedef struct CnvExtractor {
    int32_t __cls;
} CnvExtractor;


void CnvExtractor___init(CnvExtractor *self);
CnvExtractor *CnvExtractor_new(void);
void CnvExtractor_process(const char * pacName, const char * index, int8_t * src, int32_t dataPos, int32_t dataSize, int32_t cnvType, File * outDir);
void CnvExtractor_extract(int8_t * segment, File * outFile, bool isChar);
int32_t CnvExtractor_readShortBE(int8_t * b, int32_t pos);
#endif
