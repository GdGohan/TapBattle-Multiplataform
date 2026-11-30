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

/* parcial: 1 TODO */
const char * CompileError_toString(CompileError *self) {
    J2CSB * sb = J2CSB_new();
    J2CSB_append(sb, ((self->severity == Severity_WARNING) ? "[AVISO] " : "[ERRO] "));
    if ((self->pacFolder != NULL)) {
        J2C_TODO("String.append");
    }
    if ((self->fileName != NULL)) {
        J2CSB_append(sb, self->fileName);
    }
    if ((self->lineNumber != NULL)) {
        J2C_TODO("String.append");
    }
    if ((self->anoIndex != NULL)) {
        J2C_TODO("String.append");
    }
    if ((self->mptIndex != NULL)) {
        J2C_TODO("String.append");
    }
    if ((self->hdatIndex != NULL)) {
        J2C_TODO("String.append");
    }
    if ((self->fieldTag != NULL)) {
        J2C_TODO("String.append");
    }
    J2C_TODO("String.append");
    if ((self->suggestion != NULL)) {
        J2C_TODO("metodo de objeto externo", "int.append");
    }
    return J2CSB_str(sb);
}

