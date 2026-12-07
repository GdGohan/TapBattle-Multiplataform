/* j2c v4: hdatChar (de hdatChar.java) */
#ifndef J2C_HDATCHAR_H
#define J2C_HDATCHAR_H

typedef struct hdatChar {
    int32_t __cls;
} hdatChar;

extern const char * * hdatChar_DOC_HDAT7;
extern const char * * hdatChar_DOC_HDAT42;
extern const char * * hdatChar_SITUACOES;
extern const char * * hdatChar_REGEN_LABELS;
extern int32_t hdatChar_DANO_STRIDE;
extern Pattern * hdatChar_DANO_TAG;
extern const char * * hdatChar_VOZ_CAMPOS;
extern const char * * hdatChar_CAMPANHA_NOMES;
extern const char * * hdatChar_DESBLOQUEIO_NOMES;

void hdatChar___init(hdatChar *self);
hdatChar *hdatChar_new(void);
bool hdatChar_processExtraction(BufferedWriter * w, int8_t * data, int32_t hdat, int32_t xsize, int32_t ysize);
int8_t * hdatChar_processBuild(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter);
void hdatChar_exHDAT0(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize);
int8_t * hdatChar_bdHDAT0(const char * block, ErrorReporter * reporter);
void hdatChar_exHDAT1(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize);
int8_t * hdatChar_bdHDAT1(const char * block, ErrorReporter * reporter);
void hdatChar_exHDAT2(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize);
int8_t * hdatChar_bdHDAT2(const char * block);
void hdatChar_exHDAT3(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize);
int8_t * hdatChar_bdHDAT3(const char * block, ErrorReporter * reporter);
int32_t hdatChar_larguraToByte(const char * block, ErrorReporter * reporter);
void hdatChar_exHDAT4(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize);
int32_t hdatChar_hdat4Stride(int32_t xsize);
int8_t * hdatChar_bdHDAT4(const char * block, int32_t xsize, ErrorReporter * reporter);
void hdatChar_exHDAT5(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize);
int8_t * hdatChar_bdHDAT5(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter);
void hdatChar_exHDAT6(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize);
int8_t * hdatChar_bdHDAT6(const char * block, int32_t xsize, ErrorReporter * reporter);
void hdatChar_exHDAT13(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize);
int8_t * hdatChar_bdHDAT13(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter);
void hdatChar_exHDATDano(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize, int32_t damageType);
int8_t * hdatChar_bdHDATDano(const char * block, ErrorReporter * reporter);
void hdatChar_exHDAT34(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize);
int8_t * hdatChar_bdHDAT34(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter);
void hdatChar_exHDAT35(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize);
int8_t * hdatChar_bdHDAT35(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter);
void hdatChar_exHDAT36(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize);
int8_t * hdatChar_bdHDAT36(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter);
void hdatChar_exHDAT37(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize);
int8_t * hdatChar_bdHDAT37(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter);
void hdatChar_exHDAT38(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize);
int8_t * hdatChar_bdHDAT38(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter);
void hdatChar_exHDAT39(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize);
int8_t * hdatChar_bdHDAT39(const char * block, ErrorReporter * reporter);
void hdatChar_exHDAT40(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize);
int8_t * hdatChar_bdHDAT40(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter);
void hdatChar_exHDAT41(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize);
int8_t * hdatChar_bdHDAT41(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter);
int8_t * hdatChar_buildIndexedRows(const char * block, int32_t xsize, int32_t ysize, const char * * nomes, int32_t hdatIndex, ErrorReporter * reporter);
int16_t hdatChar_readS16(int8_t * data, int32_t ptr);
int32_t hdatChar_readShortU(int8_t * data, int32_t ptr);
void hdatChar_writeShortAt(int8_t * data, int32_t ptr, void * value);
int32_t hdatChar_readUByte(int8_t * data, int32_t ptr);
int32_t hdatChar_readSByte(int8_t * data, int32_t ptr);
void hdatChar_writeShortLE(OutputStream * os, void * v);
const char * hdatChar_extractBlock(const char * src, const char * key);
const char * hdatChar_extractBracket(const char * src, const char * key);
int32_t hdatChar_countOccurrences(const char * haystack, const char * needle);
int32_t hdatChar_extractNivelChecked(const char * src, int32_t n, const char * fieldPath, int32_t hdatIndex, ErrorReporter * reporter);
void * hdatChar_extractOptionalChecked(const char * src, const char * regex, const char * fieldTag, int32_t hdatIndex, int32_t min, int32_t max, ErrorReporter * reporter);
int32_t hdatChar_checked(const char * src, const char * regex, const char * fieldTag, int32_t hdatIndex, int32_t min, int32_t max, ErrorReporter * reporter);
void * hdatChar_checkedS16(const char * src, const char * regex, const char * fieldTag, ErrorReporter * reporter);
int32_t hdatChar_checkedU(const char * src, const char * regex, const char * fieldTag, ErrorReporter * reporter);
int32_t hdatChar_checkedS(const char * src, const char * regex, const char * fieldTag, ErrorReporter * reporter);
void * hdatChar_checkedRawGroup(const char * raw, const char * fieldTag, int32_t hdatIndex, int32_t min, int32_t max, ErrorReporter * reporter, const char * rawLine);
void hdatChar__clinit(void);
#endif
