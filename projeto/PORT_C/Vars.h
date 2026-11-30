/* j2c v4: Vars (de DacExtractor.java) */
#ifndef J2C_VARS_H
#define J2C_VARS_H

typedef struct Vars {
    int32_t __cls;
    void * * values;
    int32_t pos;
} Vars;


void Vars___init__0(Vars *self);
Vars *Vars_new__0(void);
void Vars___init__1(Vars *self, int8_t b);
Vars *Vars_new__1(int8_t b);
Vars * Vars_add(Vars *self, void * obj);
Vars * Vars_addShort(Vars *self, int16_t s);
Vars * Vars_addInt(Vars *self, int32_t i);
#endif
