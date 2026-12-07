/* j2c v4: ExtrasBuilder (de ExtrasBuilder.java) */
#ifndef J2C_EXTRASBUILDER_H
#define J2C_EXTRASBUILDER_H

typedef struct ExtrasBuilder {
    int32_t __cls;
} ExtrasBuilder;

extern int32_t ExtrasBuilder_FUNC_PLAY_VIDEO;
extern int32_t ExtrasBuilder_FUNC_ANIM_TEX;
extern int32_t ExtrasBuilder_FUNC_REAL_OPT;
extern int32_t ExtrasBuilder_FLAG_FIXO;
extern int32_t ExtrasBuilder_FLAG_FULLSCREEN;
extern int32_t ExtrasBuilder_FLAG_STOP;
extern int32_t ExtrasBuilder_FLAG_HAS_STOP_POINT;
extern int32_t ExtrasBuilder_FLAG_MUTE_BGM;
extern int32_t ExtrasBuilder_FLAG_MUTE_SE;
extern int32_t ExtrasBuilder_FLAG_MUTE_VIDEO;
extern int32_t ExtrasBuilder_FLAG_HAS_NEW_BGM;
extern int32_t ExtrasBuilder_FLAG_END_ANO;

void ExtrasBuilder___init(ExtrasBuilder *self);
ExtrasBuilder *ExtrasBuilder_new(void);
bool ExtrasBuilder_hasExtras(MptInstance * mpt);
void ExtrasBuilder_write(ByteSink * w, MptInstance * mpt);
void ExtrasBuilder_writeFunctionPayload(ByteSink * w, ExtraFunction * f);
void ExtrasBuilder__clinit(void);
#endif
