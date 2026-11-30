/* j2c v4: Form */
#include "j2c_all.h"

void Form___init(Form *self, int32_t ch, const char * sub) {
    if (!self) return;
    (self->ch = ch);
    (self->sub = J2C_strkeep(sub));
}

Form *Form_new(int32_t ch, const char * sub) {
    Form *self = (Form *)J2C_OBJECT_CALLOC(1, sizeof(Form));
    if (!self) return NULL;
    self->__cls = Form_CLSID;
    Form___init(self, ch, sub);
    return self;
}

/* completo: 0 TODO */
bool Form_equals(Form *self, void * o) {
    if ((!J2C_isinst((const void *)(o), (int32_t)(Form_CLSID)))) {
        return false;
    }
    Form * f = ((Form *)(o));
    return ((f->ch == self->ch) && ((self->sub == NULL) ? (f->sub == NULL) : Str_eq(self->sub, f->sub)));
}

/* completo: 0 TODO */
int32_t Form_hashCode(Form *self) {
    return ((self->ch * 31) + ((self->sub == NULL) ? 0 : Str_hashCode(self->sub)));
}

/* parcial: 2 TODO */
const char * Form_toString(Form *self) {
    return ((self->sub == NULL) ? J2C_TODO("metodo de objeto sem tipo", "valueOf") : J2C_concat(J2C_concat(Str_valueOfI((int32_t)(self->ch)), "/"), self->sub));
}

