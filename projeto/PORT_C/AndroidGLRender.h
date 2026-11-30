/* j2c v4: AndroidGLRender (de AndroidGLRender.java) */
#ifndef J2C_ANDROIDGLRENDER_H
#define J2C_ANDROIDGLRENDER_H

typedef struct AndroidGLRender {
    int32_t __cls;
    KeyguardManager * _KeyguardManager;
    GlobalWork * gw;
    void * tm;
    bool bInit;
    bool bContextCreated;
    GL20 * gl20;
} AndroidGLRender;

extern bool AndroidGLRender_bDebugPause;
extern bool AndroidGLRender_bStory;

void AndroidGLRender___init(AndroidGLRender *self);
AndroidGLRender *AndroidGLRender_new(void);
GL10 * AndroidGLRender_activeGL(AndroidGLRender *self, GL10 * raw);
bool AndroidGLRender_isDeviceSupportGLES2(void);
void AndroidGLRender_InitScreen(AndroidGLRender *self, GL10 * gl10, int32_t width, int32_t height);
void AndroidGLRender_onDrawFrame(AndroidGLRender *self, GL10 * gl10);
void AndroidGLRender_onSurfaceChanged(AndroidGLRender *self, GL10 * gl10, int32_t width, int32_t height);
void AndroidGLRender_onSurfaceCreated(AndroidGLRender *self, GL10 * gl10, EGLConfig * config);
void AndroidGLRender_resumeBGM(AndroidGLRender *self);
void AndroidGLRender_suspendBGM(AndroidGLRender *self);
void AndroidGLRender_setGlobalWork(AndroidGLRender *self, GlobalWork * globalWork);
void AndroidGLRender__clinit(void);
#endif
