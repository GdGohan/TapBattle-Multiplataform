/* j2c v4: SprBuilder_2_anon2 */
#include "j2c_all.h"

void SprBuilder_2_anon2___init(SprBuilder_2_anon2 *self) {
    if (!self) return;
}

SprBuilder_2_anon2 *SprBuilder_2_anon2_new(void) {
    SprBuilder_2_anon2 *self = (SprBuilder_2_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(SprBuilder_2_anon2));
    if (!self) return NULL;
    self->__cls = SprBuilder_2_anon2_CLSID;
    SprBuilder_2_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t SprBuilder_2_anon2_compare(SprBuilder_2_anon2 *self, File * a, File * b) {
    return Str_compareTo(File_getName(a), File_getName(b));
}

