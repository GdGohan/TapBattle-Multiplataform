/* j2c v4: PacExtractor (de PacExtractor.java) */
#ifndef J2C_PACEXTRACTOR_H
#define J2C_PACEXTRACTOR_H

typedef struct PacExtractor {
    int32_t __cls;
} PacExtractor;

extern int32_t PacExtractor_TYPE_PNG;
extern int32_t PacExtractor_TYPE_ACT;
extern int32_t PacExtractor_TYPE_BIN;
extern int32_t PacExtractor_TYPE_CNV;
extern int32_t PacExtractor_TYPE_DAC;
extern int32_t PacExtractor_TYPE_SPR;
extern int32_t PacExtractor_TYPE_WAV;
extern int32_t PacExtractor_TYPE_GDT;
extern int32_t PacExtractor_TYPE_DAT;
extern int32_t PacExtractor_TYPE_DB;
extern int32_t PacExtractor_TYPE_VID;
extern int32_t PacExtractor_TYPE_WEBP;

void PacExtractor___init(PacExtractor *self);
PacExtractor *PacExtractor_new(void);
void PacExtractor_extract__0(const char * pacPath, const char * pacFileName);
void PacExtractor_extract__1(const char * pacPath, const char * pacFileName, ProgressCallback * cb);
void PacExtractor_extract__2(const char * sufix, const char * pacPath, const char * pacFileName, int8_t * src);
void PacExtractor_extractCore(const char * pacPath, const char * outBase, const char * pacFileName, int8_t * srcIn, ProgressCallback * cb);
void PacExtractor_extractZipPack(const char * pacFileName, int8_t * src, int32_t cnvType, File * outDir);
const char * PacExtractor_getFileExtension(const char * fileName);
const char * PacExtractor_guessExt(int32_t type);
void PacExtractor_processEntryWithIndex(const char * packName, const char * idx, int8_t * src, int32_t dataPos, int32_t size, int32_t type, int32_t cnvType, File * outDir);
int32_t PacExtractor_decideCnvType(const char * name);
const char * PacExtractor_decideCategory(const char * packName);
void PacExtractor_save(File * dir, const char * name, int8_t * src, int32_t pos, int32_t size);
int8_t * PacExtractor_readAllBytes(File * f);
void PacExtractor__clinit(void);
#endif
