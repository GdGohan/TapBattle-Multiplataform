/* j2c v4: ShadowBlob (de ShadowBlob.java) */
#ifndef J2C_SHADOWBLOB_H
#define J2C_SHADOWBLOB_H

typedef struct ShadowBlob {
    int32_t __cls;
} ShadowBlob;

extern bool ShadowBlob_battle;
extern bool ShadowBlob_loaded;
extern bool ShadowBlob_use;
extern bool ShadowBlob_reflection;
extern int32_t ShadowBlob_width;
extern int32_t ShadowBlob_height;
extern int32_t ShadowBlob_alpha;
extern int32_t ShadowBlob_yOffset;
extern int32_t ShadowBlob_fadeDist;
extern int32_t ShadowBlob_minScale;
extern const char * ShadowBlob_image;
extern AndroidGLTexture * ShadowBlob_tex;
extern int32_t ShadowBlob_texW;
extern int32_t ShadowBlob_texH;
extern int32_t ShadowBlob_frame;
extern int32_t * ShadowBlob_drawnFrame;

void ShadowBlob___init(ShadowBlob *self);
ShadowBlob *ShadowBlob_new(void);
void ShadowBlob_load(void);
bool ShadowBlob_reflectionMode(void);
bool ShadowBlob_enabled(void);
void ShadowBlob_newFrame(void);
bool ShadowBlob_texValid(void);
void ShadowBlob_ensureTexture(GL10 * gl);
Bitmap * ShadowBlob_makeEllipse(int32_t w, int32_t h);
void ShadowBlob_draw(GlobalWork * gw, int32_t p);
void ShadowBlob__clinit(void);
#endif
