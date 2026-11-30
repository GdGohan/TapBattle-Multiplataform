/* j2c v4: WavInfo (de SoundEffect.java) */
#ifndef J2C_WAVINFO_H
#define J2C_WAVINFO_H

typedef struct WavInfo {
    int32_t __cls;
    int32_t fmt;
    int32_t ch;
    int32_t rate;
    int32_t bits;
    int32_t dataOff;
    int32_t dataLen;
    bool pcmOk;
} WavInfo;


void WavInfo___init(WavInfo *self);
WavInfo *WavInfo_new(void);
#endif
