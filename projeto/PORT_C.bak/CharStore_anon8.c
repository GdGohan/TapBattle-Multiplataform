/* j2c v4: CharStore_anon8 */
#include "j2c_all.h"

void CharStore_anon8___init(CharStore_anon8 *self) {
    if (!self) return;
}

CharStore_anon8 *CharStore_anon8_new(CharStore *j2c_outer) {
    CharStore_anon8 *self = (CharStore_anon8 *)J2C_OBJECT_CALLOC(1, sizeof(CharStore_anon8));
    if (!self) return NULL;
    self->__cls = CharStore_anon8_CLSID;
    self->j2c_outer = j2c_outer;
    CharStore_anon8___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t CharStore_anon8_compare(CharStore_anon8 *self, CatalogEntry * a, CatalogEntry * b) {
    return (a->id - b->id);
}

