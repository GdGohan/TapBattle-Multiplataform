/* j2c v4: FormatDetector (de FormatDetector.java) */
#ifndef J2C_FORMATDETECTOR_H
#define J2C_FORMATDETECTOR_H

typedef struct FormatDetector {
    int32_t __cls;
} FormatDetector;

extern int32_t FormatDetector_UNKNOWN;
extern int32_t FormatDetector_PNG;
extern int32_t FormatDetector_APNG;
extern int32_t FormatDetector_JPEG;
extern int32_t FormatDetector_GIF;
extern int32_t FormatDetector_WEBP;
extern int32_t FormatDetector_MP4;
extern int32_t FormatDetector_WEBM;

void FormatDetector___init(FormatDetector *self);
FormatDetector *FormatDetector_new(void);
int32_t FormatDetector_detect__0(int8_t * d);
int32_t FormatDetector_detect__1(int8_t * d, int32_t off, int32_t len);
bool FormatDetector_hasActl(int8_t * d, int32_t off, int32_t len);
bool FormatDetector_isVideo__0(int32_t kind);
bool FormatDetector_isVideo__1(int8_t * d);
bool FormatDetector_isStaticImage(int32_t kind);
bool FormatDetector_isAnimatedImage(int32_t kind);
bool FormatDetector_isTexture__0(int32_t kind);
bool FormatDetector_isTexture__1(int8_t * d);
bool FormatDetector_isTexture__2(int8_t * d, int32_t off, int32_t len);
bool FormatDetector_isGIF(int8_t * d);
bool FormatDetector_isAPNG(int8_t * d);
const char * FormatDetector_extension(int32_t kind);
const char * FormatDetector_name(int32_t kind);
void FormatDetector__clinit(void);
#endif
