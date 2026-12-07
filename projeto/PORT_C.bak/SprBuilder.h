/* j2c v4: SprBuilder (de SprBuilder.java) */
#ifndef J2C_SPRBUILDER_H
#define J2C_SPRBUILDER_H

typedef struct SprBuilder {
    int32_t __cls;
} SprBuilder;

extern Pattern * SprBuilder_PSZ_P;
extern Pattern * SprBuilder_PCO_P;
extern Pattern * SprBuilder_SSZ_P;
extern Pattern * SprBuilder_SCO_P;
extern Pattern * SprBuilder_FCO_P;
extern Pattern * SprBuilder_LP_P;
extern Pattern * SprBuilder_TP_P;
extern Pattern * SprBuilder_START_P;
extern Pattern * SprBuilder_TIME_P;
extern Pattern * SprBuilder_IMG_P;
extern Pattern * SprBuilder_TRANSITION_P;
extern Pattern * SprBuilder_OPACITY_P;
extern Pattern * SprBuilder_MODE_P;
extern Pattern * SprBuilder_ROT_P;
extern Pattern * SprBuilder_FLIP_P;
extern Pattern * SprBuilder_FIELD_FLIP_X_P;
extern Pattern * SprBuilder_FIELD_FLIP_Y_P;
extern Pattern * SprBuilder_CROP_P;
extern Pattern * SprBuilder_MID_P;
extern Pattern * SprBuilder_FIELD_X_P;
extern Pattern * SprBuilder_FIELD_Y_P;
extern Pattern * SprBuilder_FIELD_W_P;
extern Pattern * SprBuilder_FIELD_H_P;
extern double SprBuilder_EASE_PARAM_NOT;

void SprBuilder___init(SprBuilder *self);
SprBuilder *SprBuilder_new(void);
void SprBuilder_build__0(File * sprDir);
void SprBuilder_build__1(File * sprDir, ErrorReporter * reporter);
const char * SprBuilder_stripTxtExtension(const char * name);
void SprBuilder_writeFile(File * target, int8_t * data);
int8_t * SprBuilder_buildBinFromText__0(InputStream * in);
int8_t * SprBuilder_buildBinFromText__1(File * txtFile, File * sprDir, ErrorReporter * reporter);
int8_t * SprBuilder_buildBinFromText__2(const char * fullText, const char * fileName, File * sprDir, ErrorReporter * reporter);
LayerBlock * SprBuilder_parseLayerBlock(const char * layerText, ErrCtx * ctx);
RawFr * SprBuilder_parseRawFr(const char * frText, ErrCtx * ctx);
bool SprBuilder_parseYesNo(const char * text, Pattern * p);
double SprBuilder_parseTransition(const char * text, ErrCtx * ctx);
ResolvedFr * SprBuilder_resolveFrKeyframe(RawFr * raw, File * sprDir, J2CMap * imageDimsCache, ErrCtx * ctx);
void SprBuilder_expandLayerIntoTicks(LayerBlock * layer, int32_t fco, File * sprDir, J2CMap * imageDimsCache, int32_t * imgOut, double * midXOut, double * midYOut, double * midWOut, double * midHOut, double * rotOut, bool * flipXOut, bool * flipYOut, double * cropXOut, double * cropYOut, double * cropWOut, double * cropHOut, int32_t * alphaOut, int32_t * modeOut, ErrCtx * ctx);
double SprBuilder_effectiveProgress(double rawProgress, double easeParam);
void SprBuilder_writeTick(int32_t tick, int32_t img, double midX, double midY, double midW, double midH, double rot, bool flipX, bool flipY, double cropX, double cropY, double cropW, double cropH, int32_t alpha, int32_t mode, int32_t * imgOut, double * midXOut, double * midYOut, double * midWOut, double * midHOut, double * rotOut, bool * flipXOut, bool * flipYOut, double * cropXOut, double * cropYOut, double * cropWOut, double * cropHOut, int32_t * alphaOut, int32_t * modeOut);
double SprBuilder_lerp(double a, double b, double t);
int32_t * SprBuilder_getImageDims(int32_t imgIndex, File * sprDir, J2CMap * cache);
int32_t * SprBuilder_readPngDims(File * f);
int32_t * SprBuilder_readWebpDims(File * f);
J2CList * SprBuilder_splitTopLevelBlocks(const char * text, const char * prefix);
const char * SprBuilder_extractBraceBlock(const char * text, const char * name);
int32_t SprBuilder_findMatchingBrace(const char * text, int32_t openPos);
double * SprBuilder_extractRect(const char * text, Pattern * outerPattern, const char * fieldTag, ErrCtx * ctx);
void SprBuilder_writeQuadFlippedAndRotated(ByteArrayOutputStream * out, double x, double y, double w, double h, double rotDegrees, bool flipX, bool flipY);
void SprBuilder_writeQuadFromRect(ByteArrayOutputStream * out, double x, double y, double w, double h);
int32_t SprBuilder_i(const char * s);
int8_t * SprBuilder_finalizeBin(int32_t count, J2CList * offs, J2CList * szs, ByteArrayOutputStream * data);
double SprBuilder_extractDouble(const char * src, Pattern * p);
int32_t SprBuilder_extractIntChecked(const char * src, Pattern * p, const char * fieldTag, ErrCtx * ctx, int32_t min, int32_t max);
const char * SprBuilder_readFileUtf8(File * f);
int8_t * SprBuilder_readFullFileBytes(File * f);
const char * SprBuilder_idx3(int32_t i);
void SprBuilder_writeShortLE(OutputStream * os, int32_t v);
void SprBuilder_writeIntLE(OutputStream * os, int32_t v);
void SprBuilder__clinit(void);
#endif
