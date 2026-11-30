/* j2c v4: ActExtractor (de ActExtractor.java) */
#ifndef J2C_ACTEXTRACTOR_H
#define J2C_ACTEXTRACTOR_H

typedef struct ActExtractor {
    int32_t __cls;
} ActExtractor;


void ActExtractor___init(ActExtractor *self);
ActExtractor *ActExtractor_new(void);
void ActExtractor_process(const char * pacName, const char * index, int8_t * src, int32_t dataPos, int32_t dataSize, File * outDir);
void ActExtractor_saveRaw(int8_t * data, File * out);
void ActExtractor_dumpLogic(int8_t * data, File * out);
void ActExtractor_dumpHex(int8_t * data, File * out);
#endif
