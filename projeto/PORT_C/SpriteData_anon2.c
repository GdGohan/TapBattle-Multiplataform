/* j2c v4: SpriteData_anon2 */
#include "j2c_all.h"

void SpriteData_anon2___init(SpriteData_anon2 *self) {
    if (!self) return;
}

SpriteData_anon2 *SpriteData_anon2_new(SpriteData *j2c_outer) {
    SpriteData_anon2 *self = (SpriteData_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(SpriteData_anon2));
    if (!self) return NULL;
    self->__cls = SpriteData_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    SpriteData_anon2___init(self);
    return self;
}

/* parcial: 3 TODO */
int32_t SpriteData_anon2_compare(SpriteData_anon2 *self, ZipEntry * a, ZipEntry * b) {
    return J2C_TODO("metodo de objeto sem tipo", "compareToIgnoreCase");
}

