/* j2c v4: Result */
#include "j2c_all.h"

void Result___init(Result *self) {
    if (!self) return;
}

Result *Result_new(void) {
    Result *self = (Result *)J2C_OBJECT_CALLOC(1, sizeof(Result));
    if (!self) return NULL;
    self->__cls = Result_CLSID;
    self->messages = J2CList_new();
    Result___init(self);
    return self;
}

/* completo: 0 TODO */
const char * Result_toString(Result *self) {
    return J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(Str_valueOfI((int32_t)(self->converted)), " convertido(s), "), Str_valueOfI((int32_t)(self->failed))), " falha(s), "), Str_valueOfI((int32_t)(self->divergent))), " divergente(s)");
}

