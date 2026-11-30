/* j2c v4: ResolvedFr (de SprBuilder.java) */
#ifndef J2C_RESOLVEDFR_H
#define J2C_RESOLVEDFR_H

typedef struct ResolvedFr {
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
    int32_t opacity;
    int32_t mode;
} ResolvedFr;


void ResolvedFr___init(ResolvedFr *self);
ResolvedFr *ResolvedFr_new(void);
#endif
