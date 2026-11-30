/* j2c v4: CompileError (de CompileError.java) */
#ifndef J2C_COMPILEERROR_H
#define J2C_COMPILEERROR_H

typedef struct CompileError {
    int32_t __cls;
    int32_t severity;
    const char * fileKind;
    const char * fileName;
    const char * pacFolder;
    const char * rawLine;
    const char * fieldTag;
    const char * message;
    const char * suggestion;
    void * lineNumber;
    void * anoIndex;
    void * mptIndex;
    void * hdatIndex;
} CompileError;


void CompileError___init(CompileError *self, Builder * b);
CompileError *CompileError_new(Builder * b);
Builder * CompileError_builder(void);
const char * CompileError_toString(CompileError *self);
#endif
