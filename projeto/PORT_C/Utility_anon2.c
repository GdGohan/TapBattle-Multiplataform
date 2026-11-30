/* j2c v4: Utility_anon2 */
#include "j2c_all.h"

void Utility_anon2___init(Utility_anon2 *self) {
    if (!self) return;
}

Utility_anon2 *Utility_anon2_new(const char * j2c_cap_str) {
    Utility_anon2 *self = (Utility_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(Utility_anon2));
    if (!self) return NULL;
    self->__cls = Utility_anon2_CLSID;
    self->str = J2C_strkeep(j2c_cap_str);
    Utility_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void Utility_anon2_run(Utility_anon2 *self) {
    Toast_show(Toast_makeText(Utility_activ, self->str, 0));
}

