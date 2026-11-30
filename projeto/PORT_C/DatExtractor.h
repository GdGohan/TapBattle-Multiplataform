/* j2c v4: DatExtractor (de DatExtractor.java) */
#ifndef J2C_DATEXTRACTOR_H
#define J2C_DATEXTRACTOR_H

typedef struct DatExtractor {
    int32_t __cls;
} DatExtractor;


void DatExtractor___init(DatExtractor *self);
DatExtractor *DatExtractor_new(void);
void DatExtractor_process(const char * pacName, const char * index, int8_t * src, int32_t dataPos, int32_t dataSize, File * outDir);
void DatExtractor_saveRaw(int8_t * data, File * out);
void DatExtractor_dumpLogic(int8_t * data, File * out);
void DatExtractor_dumpStrings(int8_t * data, File * out);
bool DatExtractor_isSane(const char * s);
void DatExtractor_dumpHex(int8_t * data, File * out);
#endif
