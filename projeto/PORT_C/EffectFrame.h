/* j2c v4: EffectFrame (de Effects.java) */
#ifndef J2C_EFFECTFRAME_H
#define J2C_EFFECTFRAME_H

typedef struct EffectFrame {
    int32_t __cls;
    const char * imageName;
    int32_t xoffset;
    int32_t yoffset;
    int32_t duration;
    float xscale;
    float yscale;
    float angle;
    bool vertflip;
    bool horzflip;
    int32_t blendMode;
    int32_t colorR;
    int32_t colorG;
    int32_t colorB;
    int32_t colorA;
    AndroidGLTexture * texture;
    int32_t textureId;
    int32_t width;
    int32_t height;
    int32_t * localVertex;
} EffectFrame;


void EffectFrame___init(EffectFrame *self);
EffectFrame *EffectFrame_new(void);
#endif
