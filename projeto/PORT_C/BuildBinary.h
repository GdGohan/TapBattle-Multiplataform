/* j2c v4: BuildBinary (de BuildBinary.java) */
#ifndef J2C_BUILDBINARY_H
#define J2C_BUILDBINARY_H

typedef struct BuildBinary {
    int32_t __cls;
} BuildBinary;


void BuildBinary___init(BuildBinary *self);
BuildBinary *BuildBinary_new(void);
int8_t * BuildBinary_buildSprBinFromTxtBytes(int8_t * txtBytes);
int8_t * BuildBinary_buildBinFromTxtBytes(int8_t * txtBytes);
int8_t * BuildBinary_buildCnvFromTxtBytes(int8_t * txtBytes, bool isChar);
int8_t * BuildBinary_buildDacFromTxtBytes(int8_t * txtBytes);
int8_t * BuildBinary_buildBinFromTxtSpecial(int8_t * txtBytes, const char * name);
int8_t * BuildBinary_readAllBytes(InputStream * is);
const char * BuildBinary_decodeTxt(int8_t * data);
#endif
