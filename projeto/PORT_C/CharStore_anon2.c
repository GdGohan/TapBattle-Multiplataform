/* j2c v4: CharStore_anon2 */
#include "j2c_all.h"

void CharStore_anon2___init(CharStore_anon2 *self) {
    if (!self) return;
}

CharStore_anon2 *CharStore_anon2_new(CharStore *j2c_outer) {
    CharStore_anon2 *self = (CharStore_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(CharStore_anon2));
    if (!self) return NULL;
    self->__cls = CharStore_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    CharStore_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t CharStore_anon2_compare(CharStore_anon2 *self, CatalogEntry * a, CatalogEntry * b) {
    return (a->id - b->id);
}

