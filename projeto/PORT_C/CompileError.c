/* j2c v4: CompileError */
#include "j2c_all.h"

void CompileError___init(CompileError *self, Builder * b) {
    if (!self) return;
    (self->severity = b->severity);
    (self->fileKind = J2C_strkeep(b->fileKind));
    (self->fileName = J2C_strkeep(b->fileName));
    (self->pacFolder = J2C_strkeep(b->pacFolder));
    (self->rawLine = J2C_strkeep(b->rawLine));
    (self->fieldTag = J2C_strkeep(b->fieldTag));
    (self->message = J2C_strkeep(b->message));
    (self->suggestion = J2C_strkeep(b->suggestion));
    (self->lineNumber = b->lineNumber);
    (self->anoIndex = b->anoIndex);
    (self->mptIndex = b->mptIndex);
    (self->hdatIndex = b->hdatIndex);
}

CompileError *CompileError_new(Builder * b) {
    CompileError *self = (CompileError *)J2C_OBJECT_CALLOC(1, sizeof(CompileError));
    if (!self) return NULL;
    self->__cls = CompileError_CLSID;
    CompileError___init(self, b);
    return self;
}

/* completo: 0 TODO */
Builder * CompileError_builder(void) {
    return Builder_new();
}

/* completo: 0 TODO */
const char * CompileError_toString(CompileError *self) {
    J2CSB * sb = J2CSB_new();
    J2CSB_append(sb, ((self->severity == Severity_WARNING) ? "[AVISO] " : "[ERRO] "));
    if ((self->pacFolder != NULL)) {
        J2CSB_appendC(J2CSB_append(sb, self->pacFolder), '/');
    }
    if ((self->fileName != NULL)) {
        J2CSB_append(sb, self->fileName);
    }
    if ((self->lineNumber != NULL)) {
        J2CSB_append(J2CSB_appendC(sb, ':'), Str_valueOfI(J2C_unboxi(self->lineNumber)));
    }
    if ((self->anoIndex != NULL)) {
        J2CSB_append(J2CSB_append(sb, " ANO_"), Str_valueOfI(J2C_unboxi(self->anoIndex)));
    }
    if ((self->mptIndex != NULL)) {
        J2CSB_append(J2CSB_append(sb, " MPT_"), Str_valueOfI(J2C_unboxi(self->mptIndex)));
    }
    if ((self->hdatIndex != NULL)) {
        J2CSB_append(J2CSB_append(sb, " HDAT_"), Str_valueOfI(J2C_unboxi(self->hdatIndex)));
    }
    if ((self->fieldTag != NULL)) {
        J2CSB_append(J2CSB_append(sb, " "), self->fieldTag);
    }
    J2CSB_append(J2CSB_append(sb, " - "), self->message);
    if ((self->suggestion != NULL)) {
        J2CSB_appendC(J2CSB_append(J2CSB_append(sb, " (sugestão: "), self->suggestion), ')');
    }
    return J2CSB_str(sb);
}

