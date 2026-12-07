/* j2c v4: AndroidGLTexture (de AndroidGLTexture.java) */
#ifndef J2C_ANDROIDGLTEXTURE_H
#define J2C_ANDROIDGLTEXTURE_H

typedef struct AndroidGLTexture {
    int32_t __cls;
    int32_t height;
    int32_t * tex;
    int32_t width;
    ImageDecoder * decoder;
    int32_t currentLoop;
    bool isGif;
    bool isApng;
    bool isVideo;
    VideoTexture * video;
    bool usedThisFrame;
    int64_t lastFrameTime;
    int32_t currentFrame;
    bool textureCreated;
    int32_t loopCount;
    APNG * apng;
    bool isSmooth;
    J2CList * apngFrames;
    J2CList * apngDelays;
    int32_t apngIndex;
} AndroidGLTexture;

extern const char * AndroidGLTexture_TAG;
extern J2CList * AndroidGLTexture__registry;

void AndroidGLTexture___init__0(AndroidGLTexture *self, GL10 * gl, const char * assetFileName);
AndroidGLTexture *AndroidGLTexture_new__0(GL10 * gl, const char * assetFileName);
void AndroidGLTexture___init__1(AndroidGLTexture *self);
AndroidGLTexture *AndroidGLTexture_new__1(void);
void AndroidGLTexture_invalidateAll(void);
bool AndroidGLTexture_isVideoSupported(void);
bool AndroidGLTexture_isGIF(AndroidGLTexture *self);
bool AndroidGLTexture_isAPNG(AndroidGLTexture *self);
bool AndroidGLTexture_isVideo(AndroidGLTexture *self);
bool AndroidGLTexture_initGIF(AndroidGLTexture *self, GL10 * gl, int8_t * bArr, int32_t offset, int32_t length, bool smooth, int32_t loopCount);
void AndroidGLTexture_updateGIFFrame(AndroidGLTexture *self, GL10 * gl);
bool AndroidGLTexture_initAPNG(AndroidGLTexture *self, GL10 * gl, int8_t * bArr, int32_t offset, int32_t length, bool smooth);
void AndroidGLTexture_updateAPNGFrame(AndroidGLTexture *self, GL10 * gl);
bool AndroidGLTexture_initVideo(AndroidGLTexture *self, GL10 * gl, int8_t * bArr, int32_t offset, int32_t length, int32_t kind, bool smooth);
void AndroidGLTexture_updateVideoFrame(AndroidGLTexture *self, GL10 * gl);
void AndroidGLTexture_pauseVideo(AndroidGLTexture *self);
void AndroidGLTexture_resumeVideo(AndroidGLTexture *self);
void AndroidGLTexture_releaseVideo(AndroidGLTexture *self, bool glValid);
bool AndroidGLTexture_uploadFrame(AndroidGLTexture *self, GL10 * gl, Bitmap * frame, bool smooth);
bool AndroidGLTexture_loadTexture__0(AndroidGLTexture *self, int32_t i, int32_t i2, int32_t i3, int32_t i4, bool z);
bool AndroidGLTexture_loadTexture__1(AndroidGLTexture *self, GL10 * gl10, Bitmap * bitmap, bool smooth);
bool AndroidGLTexture_loadTexture__2(AndroidGLTexture *self, GL10 * gl10, int8_t * bArr);
bool AndroidGLTexture_loadTexture__3(AndroidGLTexture *self, GL10 * gl10, int8_t * bArr, int32_t i, int32_t i2, bool z, int32_t chrId);
bool AndroidGLTexture_loadTexture__4(AndroidGLTexture *self, GL10 * gl10, int8_t * bArr, int32_t i, int32_t i2, bool z);
GL10 * AndroidGLTexture_glFor(GL10 * gl);
void AndroidGLTexture_Dispose(AndroidGLTexture *self, GL10 * gl10);
int32_t AndroidGLTexture_GetHeight(AndroidGLTexture *self);
int32_t AndroidGLTexture_GetImage(AndroidGLTexture *self);
int32_t AndroidGLTexture_GetWidth(AndroidGLTexture *self);
const char * AndroidGLTexture_calculateBitmapHash(Bitmap * bitmap);
const char * AndroidGLTexture_calculateHash(int8_t * byteArray);
void AndroidGLTexture__clinit(void);
#endif
