/* j2c v4: MTLParser (de AndroidGLModel.java) */
#ifndef J2C_MTLPARSER_H
#define J2C_MTLPARSER_H

typedef struct MTLParser {
    int32_t __cls;
} MTLParser;


void MTLParser___init(MTLParser *self);
MTLParser *MTLParser_new(void);
J2CMap * MTLParser_loadMTL(Context * context, InputStream * mtlStream);
#endif
