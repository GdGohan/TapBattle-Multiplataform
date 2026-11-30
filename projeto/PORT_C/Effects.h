/* j2c v4: Effects (de Effects.java) */
#ifndef J2C_EFFECTS_H
#define J2C_EFFECTS_H

typedef struct Effects {
    int32_t __cls;
} Effects;

extern const char * Effects_TAG;
extern int32_t Effects_check;
extern J2CList * Effects_animations;
extern J2CMap * Effects_textureCache;
extern float * Effects_UV;
extern bool Effects_ready;
extern EffectAnimation * Effects_activeAnim;
extern EffectFrame * Effects_runtimeFrame;

void Effects___init(Effects *self);
Effects *Effects_new(void);
void Effects_load(GlobalWork * gw, int32_t backId);
void Effects_precalcFrames(void);
void Effects_run(GlobalWork * gw, int64_t now);
bool Effects_update(int64_t now);
void Effects_draw(GlobalWork * gw, GL10 * gl);
J2CList * Effects_parseXml(Context * ctx, int32_t backId);
void Effects_createTextures(GlobalWork * gw);
int32_t Effects_mapBlendMode(int32_t m);
const char * Effects_findAttr(const char * s, const char * a);
int32_t Effects_parseInt(const char * s, const char * a, int32_t d);
void Effects_unloadAll(void);
void Effects__clinit(void);
#endif
