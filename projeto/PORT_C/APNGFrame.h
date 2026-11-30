/* j2c v4: APNGFrame (de ImageDecoder.java) */
#ifndef J2C_APNGFRAME_H
#define J2C_APNGFRAME_H

typedef struct APNGFrame {
    int32_t __cls;
    int32_t width;
    int32_t height;
    int32_t left;
    int32_t top;
    int32_t delay;
    int32_t disposeOp;
    int32_t blendOp;
    int8_t * imageData;
} APNGFrame;


void APNGFrame___init(APNGFrame *self);
APNGFrame *APNGFrame_new(void);
#endif
