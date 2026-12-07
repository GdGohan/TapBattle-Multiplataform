/* j2c v4: DacParser (de DacParser.java) */
#ifndef J2C_DACPARSER_H
#define J2C_DACPARSER_H

typedef struct DacParser {
    int32_t __cls;
    BufferedReader * br;
    DacRebuilder * rebuilder;
    ErrorReporter * reporter;
    const char * fileName;
    const char * pacFolder;
    const char * line;
    int32_t lineNumber;
    AnoInstance * currentAno;
    MptInstance * currentMpt;
    bool inOpt;
    bool inRaz;
} DacParser;

extern const char * * DacParser_KNOWN_MPT_TAGS;
extern const char * * DacParser_KNOWN_ANO_TAGS;
extern const char * * DacParser_KNOWN_ALL_TAGS;

void DacParser___init__0(DacParser *self, InputStream * is, int32_t anoCount);
DacParser *DacParser_new__0(InputStream * is, int32_t anoCount);
void DacParser___init__1(DacParser *self, InputStream * is, int32_t anoCount, ErrorReporter * reporter, const char * fileName, const char * pacFolder);
DacParser *DacParser_new__1(InputStream * is, int32_t anoCount, ErrorReporter * reporter, const char * fileName, const char * pacFolder);
const char * DacParser_extractLeadingTag(const char * t);
bool DacParser_looksLikeRootBlockHeader(const char * t);
DacRebuilder * DacParser_parse(DacParser *self);
bool DacParser_readLine(DacParser *self);
void DacParser_reportError__0(DacParser *self, const char * fieldTag, const char * message);
void DacParser_reportError__1(DacParser *self, const char * fieldTag, const char * message, const char * suggestion);
void DacParser_checkAllTagsInLine(DacParser *self, const char * t);
bool DacParser_matchesAny(const char * tag, const char * * known);
void DacParser_reportUnknownTag(DacParser *self, const char * tag, const char * * known, const char * context);
const char * * DacParser_stripSuffixes(const char * * tags);
void * DacParser_extractAfterChecked(DacParser *self, const char * s, const char * tag, int32_t min, int32_t max);
const char * DacParser_rawValueAfter(DacParser *self, const char * s, const char * tag);
int32_t DacParser_extractInt(DacParser *self, const char * s);
int32_t DacParser_extractAfter(DacParser *self, const char * s, const char * tag);
int32_t DacParser_extractYesNot(DacParser *self, const char * s, const char * tag);
int32_t DacParser_pixelsToInternal(DacParser *self, const char * s, const char * tag);
void DacParser_handleAnoHeader(DacParser *self, const char * t);
void DacParser_handlePrio(DacParser *self, const char * t);
void DacParser_handleLink(DacParser *self, const char * t);
void DacParser_handleMptHeader(DacParser *self, const char * t);
void DacParser_handleMid(DacParser *self, const char * t);
void DacParser_handleHit(DacParser *self, const char * t);
void DacParser_handleOptLine(DacParser *self, const char * t);
void DacParser_handleRazLine(DacParser *self, const char * t);
void DacParser__clinit(void);
#endif
