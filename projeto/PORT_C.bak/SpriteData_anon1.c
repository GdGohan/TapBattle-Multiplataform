/* j2c v4: SpriteData_anon1 */
#include "j2c_all.h"

void SpriteData_anon1___init(SpriteData_anon1 *self) {
    if (!self) return;
}

SpriteData_anon1 *SpriteData_anon1_new(SpriteData *j2c_outer) {
    SpriteData_anon1 *self = (SpriteData_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(SpriteData_anon1));
    if (!self) return NULL;
    self->__cls = SpriteData_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    SpriteData_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t SpriteData_anon1_compare(SpriteData_anon1 *self, File * a, File * b) {
    return Str_compareTo(File_getName(a), File_getName(b));
}

