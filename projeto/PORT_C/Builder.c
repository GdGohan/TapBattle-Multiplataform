/* j2c v4: Builder */
#include "j2c_all.h"

void Builder___init(Builder *self) {
    if (!self) return;
}

Builder *Builder_new(void) {
    Builder *self = (Builder *)J2C_OBJECT_CALLOC(1, sizeof(Builder));
    if (!self) return NULL;
    self->__cls = Builder_CLSID;
    self->severity = Severity_ERROR;
    Builder___init(self);
    return self;
}

/* completo: 0 TODO */
Builder * Builder_severity(Builder *self, int32_t v) {
    (self->severity = v);
    return self;
}

/* completo: 0 TODO */
Builder * Builder_fileKind(Builder *self, const char * v) {
    (self->fileKind = J2C_strkeep(v));
    return self;
}

/* completo: 0 TODO */
Builder * Builder_fileName(Builder *self, const char * v) {
    (self->fileName = J2C_strkeep(v));
    return self;
}

/* completo: 0 TODO */
Builder * Builder_pacFolder(Builder *self, const char * v) {
    (self->pacFolder = J2C_strkeep(v));
    return self;
}

/* completo: 0 TODO */
Builder * Builder_rawLine(Builder *self, const char * v) {
    (self->rawLine = J2C_strkeep(v));
    return self;
}

/* completo: 0 TODO */
Builder * Builder_fieldTag(Builder *self, const char * v) {
    (self->fieldTag = J2C_strkeep(v));
    return self;
}

/* completo: 0 TODO */
Builder * Builder_message(Builder *self, const char * v) {
    (self->message = J2C_strkeep(v));
    return self;
}

/* completo: 0 TODO */
Builder * Builder_suggestion(Builder *self, const char * v) {
    (self->suggestion = J2C_strkeep(v));
    return self;
}

/* completo: 0 TODO */
Builder * Builder_lineNumber(Builder *self, void * v) {
    (self->lineNumber = v);
    return self;
}

/* completo: 0 TODO */
Builder * Builder_anoIndex(Builder *self, void * v) {
    (self->anoIndex = v);
    return self;
}

/* completo: 0 TODO */
Builder * Builder_mptIndex(Builder *self, void * v) {
    (self->mptIndex = v);
    return self;
}

/* completo: 0 TODO */
Builder * Builder_hdatIndex(Builder *self, void * v) {
    (self->hdatIndex = v);
    return self;
}

/* completo: 0 TODO */
CompileError * Builder_build(Builder *self) {
    return CompileError_new(self);
}

