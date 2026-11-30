/* j2c v4: Sk (de SketchwareUtil.java) */
#ifndef J2C_SK_H
#define J2C_SK_H

typedef struct Sk {
    int32_t __cls;
    bool val$ascending;
    bool val$isNumber;
    const char * val$key;
} Sk;


void Sk___init(Sk *self, bool z, const char * str, bool z2);
Sk *Sk_new(bool z, const char * str, bool z2);
int32_t Sk_compare(Sk *self, J2CMap * hashMap, J2CMap * hashMap2);
#endif
