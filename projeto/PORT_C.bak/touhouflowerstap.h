/* j2c v4: touhouflowerstap (de touhouflowerstap.java) */
#ifndef J2C_TOUHOUFLOWERSTAP_H
#define J2C_TOUHOUFLOWERSTAP_H

typedef struct touhouflowerstap {
    int32_t __cls;
    GlobalWork * gw;
    Context * context;
    AndroidGLView * mGLSurfaceView;
} touhouflowerstap;

extern int32_t touhouflowerstap_REQUEST_BLUETOOTH_SETUP;
extern int32_t touhouflowerstap_REQUEST_SMAP_SETUP;
extern int32_t touhouflowerstap_REQUEST_OVERLAY_PERMISSION;
extern bool touhouflowerstap_pause;
extern int32_t touhouflowerstap_totalchars;
extern int32_t touhouflowerstap_configdata;
extern int32_t touhouflowerstap_lng;
extern a * touhouflowerstap_privData;
extern int32_t touhouflowerstap_dataSize;

void touhouflowerstap___init(touhouflowerstap *self);
touhouflowerstap *touhouflowerstap_new(void);
bool touhouflowerstap_onKeyUp(touhouflowerstap *self, int32_t keyCode, KeyEvent * event);
bool touhouflowerstap_onGenericMotionEvent(touhouflowerstap *self, MotionEvent * event);
void touhouflowerstap_getLocale(touhouflowerstap *self);
void touhouflowerstap_onActivityResult(touhouflowerstap *self, int32_t i, int32_t i2, Intent * intent);
void touhouflowerstap_onDestroy(touhouflowerstap *self);
void touhouflowerstap_clearAppCache(touhouflowerstap *self, Context * context);
bool touhouflowerstap_deleteDir(touhouflowerstap *self, File * dir);
bool touhouflowerstap_onKeyDown(touhouflowerstap *self, int32_t i, KeyEvent * keyEvent);
void touhouflowerstap_onLowMemory(touhouflowerstap *self);
void touhouflowerstap_onPause(touhouflowerstap *self);
void touhouflowerstap_onRestart(touhouflowerstap *self);
void touhouflowerstap_onResume(touhouflowerstap *self);
void touhouflowerstap_onStart(touhouflowerstap *self);
void touhouflowerstap_onStop(touhouflowerstap *self);
void touhouflowerstap_onCreate(touhouflowerstap *self, Bundle * bundle);
void touhouflowerstap_setTotalChars(void);
void touhouflowerstap_ensureTotalChars(int32_t n);
void touhouflowerstap_addNewChar(void);
int32_t touhouflowerstap_countCharFiles(Context * context);
int32_t touhouflowerstap_countCharFilesInAssets(Context * context);
int32_t touhouflowerstap_countCardFiles(Context * context);
int32_t touhouflowerstap_countCardFilesInAssets(Context * context);
void touhouflowerstap__clinit(void);
void touhouflowerstap_pspCreate(touhouflowerstap *self);
#endif
