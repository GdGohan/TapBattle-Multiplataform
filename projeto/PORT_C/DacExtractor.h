/* j2c v4: DacExtractor (de DacExtractor.java) */
#ifndef J2C_DACEXTRACTOR_H
#define J2C_DACEXTRACTOR_H

typedef struct DacExtractor {
    int32_t __cls;
} DacExtractor;

extern ActNode * * DacExtractor_nodes;
extern bool DacExtractor_legacyExpanded;
extern bool DacExtractor_trailerExpanded;

void DacExtractor___init(DacExtractor *self);
DacExtractor *DacExtractor_new(void);
int8_t * DacExtractor_readAllBytes(File * file);
void DacExtractor_process(const char * pacName, const char * index, int8_t * src, int32_t dataPos, int32_t dataSize, int32_t cnvType, File * outDir);
void DacExtractor_dumpDacBytes(int8_t * src, int32_t offset, int32_t len, File * outputFile);
void DacExtractor_dumpDac(File * inputDAC, File * outputFile);
const char * DacExtractor_fixedToPixels(int32_t v);
void DacExtractor_DacExtractor(BufReader * reader, Printer * printer);
void DacExtractor__clinit(void);
#endif
