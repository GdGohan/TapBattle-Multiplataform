/* j2c v4: Utility_anon1 */
#include "j2c_all.h"

void Utility_anon1___init(Utility_anon1 *self) {
    if (!self) return;
}

Utility_anon1 *Utility_anon1_new(const char * j2c_cap_str) {
    Utility_anon1 *self = (Utility_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(Utility_anon1));
    if (!self) return NULL;
    self->__cls = Utility_anon1_CLSID;
    self->str = J2C_strkeep(j2c_cap_str);
    Utility_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void Utility_anon1_run(Utility_anon1 *self) {
    Toast_show(Toast_makeText(Utility_activ, self->str, 0));
}

