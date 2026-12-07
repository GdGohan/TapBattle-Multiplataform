/* j2c v4: CnvBuilder (de CnvBuilder.java) */
#ifndef J2C_CNVBUILDER_H
#define J2C_CNVBUILDER_H

typedef struct CnvBuilder {
    int32_t __cls;
} CnvBuilder;

extern int32_t CnvBuilder_IO_BUFFER;
extern Pattern * CnvBuilder_CNV_PATTERN;
extern Pattern * CnvBuilder_SPR_HEADER_PATTERN;

void CnvBuilder___init(CnvBuilder *self);
CnvBuilder *CnvBuilder_new(void);
int8_t * CnvBuilder_build__0(const char * packName, File * cnvFile);
int8_t * CnvBuilder_build__1(const char * packName, File * cnvFile, ErrorReporter * reporter);
int8_t * CnvBuilder_build__2(const char * packName, const char * content);
int8_t * CnvBuilder_build__3(const char * packName, const char * content, const char * fileName, ErrorReporter * reporter);
void CnvBuilder_checkForMalformedRecords(const char * packName, const char * fileName, const char * content, ErrorReporter * reporter);
int32_t CnvBuilder_countLines(const char * content, int32_t uptoIndex);
const char * CnvBuilder_extractLineAt(const char * content, int32_t index);
void CnvBuilder_writeShortBE(OutputStream * os, int32_t v);
const char * CnvBuilder_readFastText(File * f);
void CnvBuilder__clinit(void);
#endif
