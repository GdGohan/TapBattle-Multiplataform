/* j2c v4: BuildBinary */
#include "j2c_all.h"

void BuildBinary___init(BuildBinary *self) {
    if (!self) return;
}

BuildBinary *BuildBinary_new(void) {
    BuildBinary *self = (BuildBinary *)J2C_OBJECT_CALLOC(1, sizeof(BuildBinary));
    if (!self) return NULL;
    self->__cls = BuildBinary_CLSID;
    BuildBinary___init(self);
    return self;
}

/* completo: 0 TODO */
int8_t * BuildBinary_buildSprBinFromTxtBytes(int8_t * txtBytes) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    return NULL;
}

/* completo: 0 TODO */
int8_t * BuildBinary_buildBinFromTxtBytes(int8_t * txtBytes) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    return NULL;
}

/* completo: 0 TODO */
int8_t * BuildBinary_buildCnvFromTxtBytes(int8_t * txtBytes, bool isChar) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    return NULL;
}

/* completo: 0 TODO */
int8_t * BuildBinary_buildDacFromTxtBytes(int8_t * txtBytes) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    return NULL;
}

/* completo: 0 TODO */
int8_t * BuildBinary_buildBinFromTxtSpecial(int8_t * txtBytes, const char * name) {
    return NULL;
}

/* completo: 0 TODO */
int8_t * BuildBinary_readAllBytes(InputStream * is) {
    ByteArrayOutputStream * baos = ByteArrayOutputStream_new();
    int8_t * buf = J2C_NEWARR(int8_t, 8192);
    int32_t r;
    while (((r = InputStream_readArray(is, buf)) != (-1))) {
        {
        ByteArrayOutputStream_write(baos, buf, 0, r);
        }
    }
    return ByteArrayOutputStream_toByteArray(baos);
}

/* parcial: 4 TODO */
const char * BuildBinary_decodeTxt(int8_t * data) {
    CharsetDetector * detector = J2C_TODO("new de classe externa", "CharsetDetector");
    J2C_TODO("metodo de objeto externo", "CharsetDetector.setText");
    CharsetMatch * match = J2C_TODO("metodo de objeto externo", "CharsetDetector.detect");
    const char * txt = NULL;
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (txt = J2C_TODO("metodo de objeto externo", "CharsetMatch.getString"));
    return txt;
}

