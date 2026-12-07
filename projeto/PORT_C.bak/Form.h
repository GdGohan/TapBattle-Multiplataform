/* j2c v4: Form (de CharT.java) */
#ifndef J2C_FORM_H
#define J2C_FORM_H

typedef struct Form {
    int32_t __cls;
    int32_t ch;
    const char * sub;
} Form;


void Form___init(Form *self, int32_t ch, const char * sub);
Form *Form_new(int32_t ch, const char * sub);
bool Form_equals(Form *self, void * o);
int32_t Form_hashCode(Form *self);
const char * Form_toString(Form *self);
#endif
