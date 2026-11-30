/* j2c v4: offscreen (de offscreen.java) */
#ifndef J2C_OFFSCREEN_H
#define J2C_OFFSCREEN_H

typedef struct offscreen {
    int32_t __cls;
    int32_t height;
    int32_t width;
    float * __coord;
    int32_t * __vertex;
    Bitmap * _base;
    IntBuffer * _frameBuffer;
    bool bFOB;
    int32_t * colorbuffers;
    int32_t * depthbuffers;
    int32_t * framebuffers;
    int32_t * framebuffersOld;
    int32_t * tex;
    int32_t texHeight;
    int32_t texWidth;
    bool bNeedReinit;
} offscreen;

extern const char * offscreen_TAG;

void offscreen___init(offscreen *self);
offscreen *offscreen_new(void);
bool offscreen_Init(offscreen *self, GL10 * gl10, int32_t i, int32_t i2);
void offscreen_invalidateGL(offscreen *self);
void offscreen_bind(offscreen *self, GL10 * gl10, GlobalWork * gw);
void offscreen_bindClear(offscreen *self, GL10 * gl10, GlobalWork * gw);
void offscreen_draw(offscreen *self, GL10 * gl10, int32_t i, int32_t i2, int32_t i3, int32_t i4);
bool offscreen_CreateBitmap(offscreen *self, GL10 * gl10, int32_t i, int32_t i2);
void offscreen_Dispose(offscreen *self, GL10 * gl10);
void offscreen__clinit(void);
#endif
