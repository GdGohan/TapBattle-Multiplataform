/* j2c v4: VidFunction (de ExtrasParser.java) */
#ifndef J2C_VIDFUNCTION_H
#define J2C_VIDFUNCTION_H

typedef struct VidFunction {
    int32_t __cls;
    int32_t skip;
    int32_t width;
    int32_t height;
    bool muteBgm;
    bool muteSe;
    bool muteVideo;
    bool endAno;
    bool fullscreen;
    bool fixo;
    bool hasNewBgm;
    int32_t newBgmId;
    bool stopEnabled;
    bool hasStopPoint;
    int32_t stopAno;
    int32_t stopMpt;
} VidFunction;


void VidFunction___init(VidFunction *self);
VidFunction *VidFunction_new(void);
int32_t VidFunction_code(VidFunction *self);
#endif
