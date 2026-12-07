/* j2c v4: SprBuilder (de SprBuilder.java) */
#ifndef J2C_SPRBUILDER_2_H
#define J2C_SPRBUILDER_2_H

typedef struct SprBuilder_2 {
    int32_t __cls;
} SprBuilder_2;

extern int32_t SprBuilder_2_IO_BUFFER;
extern Pattern * SprBuilder_2_COUNT_P;
extern Pattern * SprBuilder_2_PSZ_P;
extern Pattern * SprBuilder_2_PCO_P;
extern Pattern * SprBuilder_2_SSZ_P;
extern Pattern * SprBuilder_2_SCO_P;
extern Pattern * SprBuilder_2_FCO_P;
extern Pattern * SprBuilder_2_LP_P;
extern Pattern * SprBuilder_2_TP_P;
extern Pattern * SprBuilder_2_IMG_P;
extern Pattern * SprBuilder_2_VT_P;
extern Pattern * SprBuilder_2_UV_P;
extern Pattern * SprBuilder_2_A_P;
extern Pattern * SprBuilder_2_M_P;

void SprBuilder_2___init(SprBuilder_2 *self);
SprBuilder_2 *SprBuilder_2_new(void);
void SprBuilder_2_build(File * sprDir);
int8_t * SprBuilder_2_buildBinFromText__0(File * txtFile);
int8_t * SprBuilder_2_buildBinFromText__1(InputStream * in);
void SprBuilder_2_writeQuad(ByteArrayOutputStream * out, const char * data);
int32_t SprBuilder_2_i(const char * s);
void SprBuilder_2_finalizeMovie(ByteArrayOutputStream * m, ByteArrayOutputStream * all, J2CList * sizes);
int8_t * SprBuilder_2_finalizeBin(int32_t count, J2CList * offs, J2CList * szs, ByteArrayOutputStream * data);
int32_t SprBuilder_2_extractInt(const char * src, Pattern * p);
const char * SprBuilder_2_extract(const char * src, Pattern * p);
const char * SprBuilder_2_stripTxt(const char * name);
void SprBuilder_2_writeFile(File * f, int8_t * data);
void SprBuilder_2_writeShortLE(OutputStream * os, int32_t v);
void SprBuilder_2_writeIntLE(OutputStream * os, int32_t v);
void SprBuilder_2__clinit(void);
#endif
