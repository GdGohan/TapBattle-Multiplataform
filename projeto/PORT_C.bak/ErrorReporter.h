/* j2c v4: ErrorReporter (de ErrorReporter.java) */
#ifndef J2C_ERRORREPORTER_H
#define J2C_ERRORREPORTER_H

typedef struct ErrorReporter {
    int32_t __cls;
    J2CList * errors;
} ErrorReporter;


void ErrorReporter___init(ErrorReporter *self);
ErrorReporter *ErrorReporter_new(void);
void ErrorReporter_report__0(ErrorReporter *self, CompileError * e);
void ErrorReporter_report__1(ErrorReporter *self, Builder * b);
void ErrorReporter_reportIfPresent__0(ErrorReporter * r, Builder * b);
void ErrorReporter_reportIfPresent__1(ErrorReporter * r, CompileError * e);
bool ErrorReporter_hasErrors(ErrorReporter *self);
J2CList * ErrorReporter_getErrors(ErrorReporter *self);
void ErrorReporter_clear(ErrorReporter *self);
#endif
