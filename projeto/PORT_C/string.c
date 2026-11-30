/* j2c v4: string */
#include "j2c_all.h"

int32_t string_app_name;
void string___init(string *self) {
    if (!self) return;
}

string *string_new(void) {
    string *self = (string *)J2C_OBJECT_CALLOC(1, sizeof(string));
    if (!self) return NULL;
    self->__cls = string_CLSID;
    string___init(self);
    return self;
}

void string__clinit(void) {
    string_app_name = 2131034112;
}

