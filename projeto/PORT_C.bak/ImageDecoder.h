/* j2c v4: ImageDecoder (de ImageDecoder.java) */
#ifndef J2C_IMAGEDECODER_H
#define J2C_IMAGEDECODER_H

typedef struct ImageDecoder {
    int32_t __cls;
    J2CList * frames;
    J2CList * delays;
    int32_t currentFrame;
    int32_t plays;
} ImageDecoder;

extern int8_t * ImageDecoder_PNG_SIGNATURE;

void ImageDecoder___init(ImageDecoder *self, int8_t * data, int32_t offset, int32_t length);
ImageDecoder *ImageDecoder_new(int8_t * data, int32_t offset, int32_t length);
bool ImageDecoder_isGIF(int8_t * bArr, int32_t offset, int32_t length);
int32_t ImageDecoder_getGifLoopCount(int8_t * gifBytes);
int32_t ImageDecoder_getFrameCount(ImageDecoder *self);
bool ImageDecoder_isAnimated(ImageDecoder *self);
int32_t ImageDecoder_getCurrentFrameIndex(ImageDecoder *self);
int32_t ImageDecoder_getDelay(ImageDecoder *self, int32_t index);
Bitmap * ImageDecoder_getFrame(ImageDecoder *self, int32_t index);
Bitmap * ImageDecoder_nextFrame(ImageDecoder *self);
void ImageDecoder_decode(ImageDecoder *self, int8_t * data, int32_t offset, int32_t length);
void ImageDecoder_decodeAPNG(ImageDecoder *self, int8_t * data, int32_t offset, int32_t length);
void ImageDecoder_decodeGIF(ImageDecoder *self, int8_t * data, int32_t offset, int32_t length);
int32_t ImageDecoder_countGifFrames(ImageDecoder *self, int8_t * data, int32_t offset, int32_t length);
bool ImageDecoder_isAPNG(int8_t * data, int32_t offset, int32_t length);
int32_t ImageDecoder_getApngLoopCount(int8_t * data, int32_t offset, int32_t length);
APNG * ImageDecoder_parse(int8_t * bytes);
int8_t * ImageDecoder_mergeIDATChunks(J2CList * chunks);
int8_t * ImageDecoder_buildFramePNG__0(APNG * apng, APNGFrame * frame);
int8_t * ImageDecoder_buildFramePNG__1(int8_t * ihdrChunk, APNGFrame * frame);
int8_t * ImageDecoder_buildIHDR(int32_t width, int32_t height, int8_t * originalIHDR);
void ImageDecoder_writeChunk(OutputStream * os, const char * type, int8_t * data);
bool ImageDecoder_isPng(int8_t * bytes);
int32_t ImageDecoder_readInt(int8_t * bytes, int32_t offset);
int32_t ImageDecoder_readShort(int8_t * bytes, int32_t offset);
int8_t * ImageDecoder_intToBytes(int32_t value);
int8_t * ImageDecoder_shortToBytes(int16_t value);
int32_t ImageDecoder_crc(const char * type, int8_t * data);
void ImageDecoder_saveAllFrames(APNG * apng, File * outputDir);
J2CList * ImageDecoder_extractAllFrames(APNG * apng);
void ImageDecoder__clinit(void);
#endif
