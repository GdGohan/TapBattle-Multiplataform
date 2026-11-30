/* j2c v4: AlphaDecoder (de AlphaDecoder.java) */
#ifndef J2C_ALPHADECODER_H
#define J2C_ALPHADECODER_H

typedef struct AlphaDecoder {
    int32_t __cls;
    bool cacheMode;
    Frame * * cacheArr;
    int32_t cacheCount;
    bool cacheDone;
    int32_t lastIdx;
    WebmAlpha * idx;
    int8_t * data;
    MediaCodec * codec;
    Thread * thread;
    bool stop;
    bool failed;
    int32_t restartGen;
    void * lock;
    ArrayDeque * ready;
    ArrayDeque * free;
    int32_t curLoop;
    int64_t lastPosUs;
    int64_t wrapBackUs;
} AlphaDecoder;

extern const char * AlphaDecoder_TAG;
extern int32_t AlphaDecoder_POOL;
extern int32_t AlphaDecoder_LOOP_SHIFT;
extern int64_t AlphaDecoder_PTS_MASK;
extern int64_t AlphaDecoder_MAX_CACHE_BYTES;

void AlphaDecoder___init(AlphaDecoder *self, WebmAlpha * idx, int8_t * data);
AlphaDecoder *AlphaDecoder_new(WebmAlpha * idx, int8_t * data);
AlphaDecoder * AlphaDecoder_open(int8_t * data, int32_t off, int32_t len);
int32_t AlphaDecoder_getWidth(AlphaDecoder *self);
int32_t AlphaDecoder_getHeight(AlphaDecoder *self);
bool AlphaDecoder_isFailed(AlphaDecoder *self);
bool AlphaDecoder_start(AlphaDecoder *self);
const char * AlphaDecoder_pickSoftwareDecoder(const char * mime);
void AlphaDecoder_run(AlphaDecoder *self);
void AlphaDecoder_runCache(AlphaDecoder *self);
bool AlphaDecoder_fill(AlphaDecoder *self, Frame * f, int32_t outIndex, int64_t taggedPts);
bool AlphaDecoder_awaitFirstFrame(AlphaDecoder *self, int64_t timeoutMs);
Frame * AlphaDecoder_pick(AlphaDecoder *self, int64_t posUs, int64_t toleranceUs);
void AlphaDecoder_restart(AlphaDecoder *self);
int32_t AlphaDecoder_meanAlpha(Frame * f);
int32_t AlphaDecoder_frameCount(AlphaDecoder *self);
int32_t AlphaDecoder_indexAt(AlphaDecoder *self, int64_t posUs);
Frame * AlphaDecoder_pickAbs(AlphaDecoder *self, int64_t target);
void AlphaDecoder_recycle(AlphaDecoder *self, Frame * f);
void AlphaDecoder_release(AlphaDecoder *self);
void AlphaDecoder__clinit(void);
#endif
