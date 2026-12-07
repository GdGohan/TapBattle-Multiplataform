/* j2c v4: TickState (de SprExtractor.java) */
#ifndef J2C_TICKSTATE_H
#define J2C_TICKSTATE_H

typedef struct TickState {
    int32_t __cls;
    int32_t img;
    double midX;
    double midY;
    double midW;
    double midH;
    double rot;
    bool flipX;
    bool flipY;
    double cropX;
    double cropY;
    double cropW;
    double cropH;
    int32_t alpha;
    int32_t mode;
} TickState;


void TickState___init(TickState *self);
TickState *TickState_new(void);
#endif
