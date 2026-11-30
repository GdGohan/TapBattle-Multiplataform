/* j2c v4: ErrorReporter */
#include "j2c_all.h"

void ErrorReporter___init(ErrorReporter *self) {
    if (!self) return;
}

ErrorReporter *ErrorReporter_new(void) {
    ErrorReporter *self = (ErrorReporter *)J2C_OBJECT_CALLOC(1, sizeof(ErrorReporter));
    if (!self) return NULL;
    self->__cls = ErrorReporter_CLSID;
    self->errors = J2C_TODO("metodo de objeto sem tipo", "synchronizedList");
    ErrorReporter___init(self);
    return self;
}

/* completo: 0 TODO */
void ErrorReporter_report__0(ErrorReporter *self, CompileError * e) {
    if ((e != NULL)) {
        J2CList_add(self->errors, (void *)(e));
    }
}

/* completo: 0 TODO */
void ErrorReporter_report__1(ErrorReporter *self, Builder * b) {
    if ((b != NULL)) {
        J2CList_add(self->errors, (void *)(Builder_build(b)));
    }
}

/* completo: 0 TODO */
void ErrorReporter_reportIfPresent__0(ErrorReporter * r, Builder * b) {
    if ((r != NULL)) {
        ErrorReporter_report__1(r, b);
    }
}

/* completo: 0 TODO */
void ErrorReporter_reportIfPresent__1(ErrorReporter * r, CompileError * e) {
    if ((r != NULL)) {
        ErrorReporter_report__0(r, e);
    }
}

/* parcial: 2 TODO */
bool ErrorReporter_hasErrors(ErrorReporter *self) {
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(self->errors); j2c_iNone++) {
        CompileError * e = (CompileError *)J2CList_get(self->errors, j2c_iNone);
        if ((e->severity == J2C_TODO("campo de objeto sem tipo", "ERROR"))) {
            return true;
        }
    }
    return false;
}

/* completo: 0 TODO */
J2CList * ErrorReporter_getErrors(ErrorReporter *self) {
    return J2CList_newCap(self->errors);
}

/* completo: 0 TODO */
void ErrorReporter_clear(ErrorReporter *self) {
    J2CList_clear(self->errors);
}

