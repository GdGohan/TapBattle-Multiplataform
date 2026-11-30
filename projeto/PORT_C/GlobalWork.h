/* j2c v4: GlobalWork (de GlobalWork.java) */
#ifndef J2C_GLOBALWORK_H
#define J2C_GLOBALWORK_H

typedef struct GlobalWork {
    int32_t __cls;
    BluetoothAdapter * BtAdapter;
    J2CMap * TouchPoints;
    int32_t TouchPush;
    J2CMap * TouchStatus;
    bool bAppPause;
    bool bBackKey;
    bool bBluetoothEnebled;
    bool bRenderStop;
    bool bResume;
    bool bThreadActive;
    Intent * bluetoothIntent;
    const char * build_model;
    int32_t * build_version;
    Context * context;
    Downloader * download;
    float fScreenGameScale;
    float fScreenScale;
    GL10 * gl;
    AndroidGLView * glview;
    int32_t iAppFree;
    int32_t iBluetoothOK;
    int32_t iFrameScalHeight;
    int32_t iFrameScalWidth;
    int32_t iLocale;
    int32_t iPauseWait;
    int32_t iScreenBaseHeight;
    int32_t iScreenBaseWidth;
    int32_t iScreenDrawOffsetX;
    int32_t iScreenDrawOffsetY;
    int32_t iScreenOffsetX;
    int32_t iScreenOffsetY;
    int32_t iScreenScalHeight;
    int32_t iScreenScalWidth;
    int32_t iScreenScalWidthMax;
    int32_t iScreenX;
    int32_t iScreenY;
    int32_t iSmapEnd;
    KeyData * keyData;
    const char * sFilesPath;
    const char * smapK;
    void * tm;
    int32_t debugValue;
    int32_t debugValue2;
} GlobalWork;


void GlobalWork___init(GlobalWork *self);
GlobalWork *GlobalWork_new(void);
void GlobalWork_Init(GlobalWork *self);
void GlobalWork_dispose(GlobalWork *self);
void * GlobalWork_getGLES(GlobalWork *self);
TCBManajer * GlobalWork_getTCBM(GlobalWork *self);
void GlobalWork_setTCBM(GlobalWork *self, void * tCBManajer);
#endif
