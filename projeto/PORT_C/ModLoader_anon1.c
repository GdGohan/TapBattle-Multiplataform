/* j2c v4: ModLoader_anon1 */
#include "j2c_all.h"

void ModLoader_anon1___init(ModLoader_anon1 *self) {
    if (!self) return;
}

ModLoader_anon1 *ModLoader_anon1_new(void) {
    ModLoader_anon1 *self = (ModLoader_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(ModLoader_anon1));
    if (!self) return NULL;
    self->__cls = ModLoader_anon1_CLSID;
    ModLoader_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t ModLoader_anon1_compare(ModLoader_anon1 *self, File * a, File * b) {
    return J2C_cmpStrIC(File_getName(a), File_getName(b));
}

