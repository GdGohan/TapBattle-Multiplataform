/* j2c v4: hdatBack (de hdatBack.java) */
#ifndef J2C_HDATBACK_H
#define J2C_HDATBACK_H

typedef struct hdatBack {
    int32_t __cls;
} hdatBack;

extern const char * * hdatBack_HEX_TABLE;

void hdatBack___init(hdatBack *self);
hdatBack *hdatBack_new(void);
bool hdatBack_processExtraction(BufferedWriter * w, int8_t * data, int32_t hdat, int32_t xsize, int32_t ysize);
int8_t * hdatBack_processBuild(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter);
void hdatBack_exHDAT0(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize);
int8_t * hdatBack_bdHDAT0(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter);
void hdatBack_exHDAT2(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize);
int8_t * hdatBack_bdHDAT2(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter);
void * hdatBack_parseByteValue(const char * raw, const char * fieldTag, int32_t hdatIndex, ErrorReporter * reporter, const char * rawLine);
void hdatBack__clinit(void);
#endif
