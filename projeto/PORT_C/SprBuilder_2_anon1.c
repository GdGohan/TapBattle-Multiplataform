/* j2c v4: SprBuilder_2_anon1 */
#include "j2c_all.h"

void SprBuilder_2_anon1___init(SprBuilder_2_anon1 *self) {
    if (!self) return;
}

SprBuilder_2_anon1 *SprBuilder_2_anon1_new(void) {
    SprBuilder_2_anon1 *self = (SprBuilder_2_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(SprBuilder_2_anon1));
    if (!self) return NULL;
    self->__cls = SprBuilder_2_anon1_CLSID;
    SprBuilder_2_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
bool SprBuilder_2_anon1_accept(SprBuilder_2_anon1 *self, File * dir, const char * name) {
    return Str_endsWith(Str_toLower(name), ".bin.txt");
}

