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
