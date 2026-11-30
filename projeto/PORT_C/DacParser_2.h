/* j2c v4: DacParser (de DacParser.java) */
#ifndef J2C_DACPARSER_2_H
#define J2C_DACPARSER_2_H

typedef struct DacParser_2 {
    int32_t __cls;
    BufferedReader * br;
    DacRebuilder * rebuilder;
    const char * line;
    AnoInstance * currentAno;
    MptInstance * currentMpt;
    bool inOpt;
    bool inRaz;
} DacParser_2;


void DacParser_2___init(DacParser_2 *self, InputStream * is, int32_t anoCount);
DacParser_2 *DacParser_2_new(InputStream * is, int32_t anoCount);
DacRebuilder * DacParser_2_parse(DacParser_2 *self);
bool DacParser_2_readLine(DacParser_2 *self);
int32_t DacParser_2_extractInt(DacParser_2 *self, const char * s);
int32_t DacParser_2_extractAfter(DacParser_2 *self, const char * s, const char * tag);
void DacParser_2_handleAnoHeader(DacParser_2 *self, const char * t);
void DacParser_2_handlePrio(DacParser_2 *self, const char * t);
void DacParser_2_handleLink(DacParser_2 *self, const char * t);
void DacParser_2_handleMptHeader(DacParser_2 *self, const char * t);
void DacParser_2_handleMid(DacParser_2 *self, const char * t);
void DacParser_2_handleHit(DacParser_2 *self, const char * t);
void DacParser_2_handleOptLine(DacParser_2 *self, const char * t);
void DacParser_2_handleRazLine(DacParser_2 *self, const char * t);
#endif
