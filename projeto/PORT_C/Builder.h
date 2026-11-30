/* j2c v4: Builder (de CompileError.java) */
#ifndef J2C_BUILDER_H
#define J2C_BUILDER_H

typedef struct Builder {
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
} Builder;


void Builder___init(Builder *self);
Builder *Builder_new(void);
Builder * Builder_severity(Builder *self, int32_t v);
Builder * Builder_fileKind(Builder *self, const char * v);
Builder * Builder_fileName(Builder *self, const char * v);
Builder * Builder_pacFolder(Builder *self, const char * v);
Builder * Builder_rawLine(Builder *self, const char * v);
Builder * Builder_fieldTag(Builder *self, const char * v);
Builder * Builder_message(Builder *self, const char * v);
Builder * Builder_suggestion(Builder *self, const char * v);
Builder * Builder_lineNumber(Builder *self, void * v);
Builder * Builder_anoIndex(Builder *self, void * v);
Builder * Builder_mptIndex(Builder *self, void * v);
Builder * Builder_hdatIndex(Builder *self, void * v);
CompileError * Builder_build(Builder *self);
#endif
