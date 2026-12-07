/* j2c v4: SprExtractor (de SprExtractor.java) */
#ifndef J2C_SPREXTRACTOR_H
#define J2C_SPREXTRACTOR_H

typedef struct SprExtractor {
    int32_t __cls;
} SprExtractor;

extern double SprExtractor_TOLERANCE_PX;
extern double SprExtractor_TOLERANCE_ALPHA;
extern double SprExtractor_TOLERANCE_ROT_DEGREES;

void SprExtractor___init(SprExtractor *self);
SprExtractor *SprExtractor_new(void);
void SprExtractor_setTolerancePx(double v);
void SprExtractor_setToleranceAlpha(double v);
void SprExtractor_setToleranceRotDegrees(double v);
void SprExtractor_process(const char * pacName, const char * index, int8_t * src, int32_t dataPos, int32_t dataSize, File * outDir);
void SprExtractor_extractMiniPac(int8_t * seg, File * sprDir);
void SprExtractor_processZipAsSpr(const char * index, int8_t * src, int32_t dataPos, int32_t dataSize, File * outDir);
int8_t * SprExtractor_sprBinExtractor(int8_t * seg, File * sprDir);
double * SprExtractor_extractQuadGeometry(int16_t * vt, double prevRot);
void SprExtractor_writeCompressedLayer(SprWriter * w, TickState * * track, int32_t fco, File * sprDir, J2CMap * imageDimsCache);
void SprExtractor_writeCompressedAnim(SprWriter * w, TickState * * track, int32_t animStart, int32_t animEnd, File * sprDir, J2CMap * imageDimsCache);
const char * SprExtractor_formatCropOrAuto(double x, double y, double w, double h, int32_t * fullDims);
const char * SprExtractor_formatMidOrAuto(double x, double y, double w, double h, double resolvedCropW, double resolvedCropH);
bool SprExtractor_fitsWithinTolerance(TickState * * track, int32_t segStart, int32_t segEnd);
double SprExtractor_fieldValue(TickState * ts, int32_t f);
bool SprExtractor_linearRegressionFits(TickState * * track, int32_t segStart, int32_t segEnd, double tolerance, int32_t field);
double SprExtractor_angleDiff(double a, double b);
int64_t SprExtractor_roundRot(double rotDegrees);
int32_t * SprExtractor_getImageDims(int32_t imgIndex, File * sprDir, J2CMap * cache);
int32_t * SprExtractor_readPngDims(File * f);
int32_t * SprExtractor_readWebpDims(File * f);
int8_t * SprExtractor_readFullFileBytes(File * f);
int16_t SprExtractor_readShortLE(int8_t * a, int32_t p);
int32_t SprExtractor_readIntLE(int8_t * a, int32_t p);
int32_t SprExtractor_readIntBE(int8_t * a, int32_t p);
int8_t * SprExtractor_slice(int8_t * src, int32_t pos, int32_t len);
void SprExtractor_saveBytes(int8_t * src, int32_t pos, int32_t size, File * out);
const char * SprExtractor_idx3(int32_t i);
void SprExtractor__clinit(void);
#endif
