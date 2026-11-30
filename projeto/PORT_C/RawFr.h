/* j2c v4: RawFr (de SprBuilder.java) */
#ifndef J2C_RAWFR_H
#define J2C_RAWFR_H

typedef struct RawFr {
    int32_t __cls;
    int32_t sourceIndex;
    int32_t time;
    int32_t img;
    double cropX;
    double cropY;
    double cropW;
    double cropH;
    double midX;
    double midY;
    double midW;
    double midH;
    double easeParam;
    int32_t opacity;
    int32_t mode;
    double rot;
    bool flipX;
    bool flipY;
} RawFr;


void RawFr___init(RawFr *self);
RawFr *RawFr_new(void);
#endif
