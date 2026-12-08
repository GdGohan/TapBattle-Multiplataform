/* j2c v4: Compiler_anon1 (de Compiler.java) */
#ifndef J2C_COMPILER_ANON1_H
#define J2C_COMPILER_ANON1_H

typedef struct Compiler_anon1 {
    int32_t __cls;
    Compiler *j2c_outer;
    int8_t * pacBytes;
    const char * pacName;
    const char * tmpSufix;
} Compiler_anon1;


void Compiler_anon1___init(Compiler_anon1 *self);
Compiler_anon1 *Compiler_anon1_new(Compiler *j2c_outer, int8_t * j2c_cap_pacBytes, const char * j2c_cap_pacName, const char * j2c_cap_tmpSufix);
void Compiler_anon1_run(Compiler_anon1 *self);
#endif
