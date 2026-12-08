/* j2c v4: Compiler_anon1 */
#include "j2c_all.h"

void Compiler_anon1___init(Compiler_anon1 *self) {
    if (!self) return;
}

Compiler_anon1 *Compiler_anon1_new(Compiler *j2c_outer, int8_t * j2c_cap_pacBytes, const char * j2c_cap_pacName, const char * j2c_cap_tmpSufix) {
    Compiler_anon1 *self = (Compiler_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(Compiler_anon1));
    if (!self) return NULL;
    self->__cls = Compiler_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    self->pacBytes = j2c_cap_pacBytes;
    self->pacName = J2C_strkeep(j2c_cap_pacName);
    self->tmpSufix = J2C_strkeep(j2c_cap_tmpSufix);
    Compiler_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void Compiler_anon1_run(Compiler_anon1 *self) {
    PacExtractor_extract__2(self->tmpSufix, Compiler_MainPath, J2C_concat(self->pacName, ".pac"), self->pacBytes);
}

