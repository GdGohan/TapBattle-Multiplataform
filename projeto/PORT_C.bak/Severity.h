/* j2c v4: Severity (de CompileError.java) */
#ifndef J2C_SEVERITY_H
#define J2C_SEVERITY_H

typedef struct Severity {
    int32_t __cls;
    CompileError *j2c_outer;
} Severity;

extern int32_t Severity_ERROR;
extern int32_t Severity_WARNING;

void Severity___init(Severity *self);
Severity *Severity_new(CompileError *j2c_outer);
#endif
