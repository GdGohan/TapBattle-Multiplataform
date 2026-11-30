/* j2c v4: CnvBuilder (de CnvBuilder.java) */
#ifndef J2C_CNVBUILDER_2_H
#define J2C_CNVBUILDER_2_H

typedef struct CnvBuilder_2 {
    int32_t __cls;
} CnvBuilder_2;

extern int32_t CnvBuilder_2_IO_BUFFER;
extern Pattern * CnvBuilder_2_CNV_PATTERN;

void CnvBuilder_2___init(CnvBuilder_2 *self);
CnvBuilder_2 *CnvBuilder_2_new(void);
int8_t * CnvBuilder_2_build__0(const char * packName, File * cnvFile);
int8_t * CnvBuilder_2_build__1(const char * packName, const char * content);
void CnvBuilder_2_writeShortBE(OutputStream * os, int32_t v);
const char * CnvBuilder_2_readFastText(File * f);
void CnvBuilder_2__clinit(void);
#endif
