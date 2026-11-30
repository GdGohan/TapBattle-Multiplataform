/* j2c v4: ExtrasExtractor (de ExtrasExtractor.java) */
#ifndef J2C_EXTRASEXTRACTOR_H
#define J2C_EXTRASEXTRACTOR_H

typedef struct ExtrasExtractor {
    int32_t __cls;
} ExtrasExtractor;

extern int32_t ExtrasExtractor_FUNC_PLAY_VIDEO;
extern int32_t ExtrasExtractor_FUNC_ANIM_TEX;
extern int32_t ExtrasExtractor_FUNC_REAL_OPT;
extern int32_t ExtrasExtractor_FLAG_FIXO;
extern int32_t ExtrasExtractor_FLAG_FULLSCREEN;
extern int32_t ExtrasExtractor_FLAG_STOP;
extern int32_t ExtrasExtractor_FLAG_HAS_STOP_POINT;
extern int32_t ExtrasExtractor_FLAG_MUTE_BGM;
extern int32_t ExtrasExtractor_FLAG_MUTE_SE;
extern int32_t ExtrasExtractor_FLAG_MUTE_VIDEO;
extern int32_t ExtrasExtractor_FLAG_HAS_NEW_BGM;
extern int32_t ExtrasExtractor_FLAG_END_ANO;

void ExtrasExtractor___init(ExtrasExtractor *self);
ExtrasExtractor *ExtrasExtractor_new(void);
bool ExtrasExtractor_isExtrasFlag(int32_t optFlag);
void ExtrasExtractor_extractAndPrint(BufReader * reader, Printer * printer);
void ExtrasExtractor_printFunctionPayload(BufReader * reader, Printer * printer, int32_t funcCode);
void ExtrasExtractor__clinit(void);
#endif
