/* j2c v4: GifFunction (de ExtrasParser.java) */
#ifndef J2C_GIFFUNCTION_H
#define J2C_GIFFUNCTION_H

typedef struct GifFunction {
    int32_t __cls;
    int32_t gifIndex;
} GifFunction;


void GifFunction___init(GifFunction *self);
GifFunction *GifFunction_new(void);
int32_t GifFunction_code(GifFunction *self);
#endif
