/* j2c v4: ExtrasParser (de ExtrasParser.java) */
#ifndef J2C_EXTRASPARSER_H
#define J2C_EXTRASPARSER_H

typedef struct ExtrasParser {
    int32_t __cls;
} ExtrasParser;

extern J2CMap * ExtrasParser__pending;
extern J2CSB * ExtrasParser__accumulating;
extern int32_t ExtrasParser__braceDepth;
extern MptInstance * ExtrasParser__accumulatingMpt;

void ExtrasParser___init(ExtrasParser *self);
ExtrasParser *ExtrasParser_new(void);
J2CList * ExtrasParser_getFunctionsFor(MptInstance * mpt);
void ExtrasParser_reset(void);
bool ExtrasParser_isExtrasLine(const char * t);
void ExtrasParser_handleLine(const char * t, MptInstance * currentMpt);
void ExtrasParser_handleVidLine(const char * t, MptInstance * currentMpt);
void ExtrasParser_handleGifLine(const char * t, MptInstance * currentMpt);
bool ExtrasParser_extractLeadingYesNot(const char * block, const char * openTag);
bool ExtrasParser_extractYesNotAfter(const char * s, const char * tag);
const char * ExtrasParser_extractRawValueAfter(const char * s, const char * tag);
bool ExtrasParser_isNotValue(const char * raw);
int32_t ExtrasParser_extractIntAfter(const char * s, const char * tag);
void ExtrasParser__clinit(void);
#endif
