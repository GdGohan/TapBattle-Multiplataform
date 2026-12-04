/* j2c v4: AndroidGLView (de AndroidGLView.java) */
#ifndef J2C_ANDROIDGLVIEW_H
#define J2C_ANDROIDGLVIEW_H

typedef struct AndroidGLView {
    int32_t __cls;
    Context * _context;
    AndroidGLRender * glRenderer;
    GlobalWork * gw;
    AndroidGLView * self;
} AndroidGLView;

extern int32_t AndroidGLView_REQUEST_BLUETOOTH_SETUP;
extern int32_t AndroidGLView_REQUEST_SMAP_SETUP;

void AndroidGLView___init(AndroidGLView *self, Context * context);
AndroidGLView *AndroidGLView_new(Context * context);
void AndroidGLView_BluetoothEnd(AndroidGLView *self);
void AndroidGLView_BluetoothStart(AndroidGLView *self);
void AndroidGLView_Dispose(AndroidGLView *self);
void AndroidGLView_LowMemory(AndroidGLView *self);
void AndroidGLView_SmapEnd(AndroidGLView *self);
void AndroidGLView_SmapStart(AndroidGLView *self);
<<<<<<< HEAD
void AndroidGLView_ConfigStart(AndroidGLView *self);
=======
>>>>>>> deec5fe (commit)
void AndroidGLView_StoreStart(AndroidGLView *self);
void AndroidGLView_onActivityResult(AndroidGLView *self, int32_t i, int32_t i2, Intent * intent);
void AndroidGLView_onPause(AndroidGLView *self);
void AndroidGLView_onResume(AndroidGLView *self);
void AndroidGLView_onStop(AndroidGLView *self);
bool AndroidGLView_onTouchEvent(AndroidGLView *self, MotionEvent * motionEvent);
void AndroidGLView_setGlobalWork(AndroidGLView *self, GlobalWork * globalWork);
void AndroidGLView_startBrowser(AndroidGLView *self, const char * str);
void AndroidGLView__clinit(void);
#endif
