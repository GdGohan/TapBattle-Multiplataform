/* j2c v4: CharStore_anon7 */
#include "j2c_all.h"

void CharStore_anon7___init(CharStore_anon7 *self) {
    if (!self) return;
}

CharStore_anon7 *CharStore_anon7_new(CharStore *j2c_outer) {
    CharStore_anon7 *self = (CharStore_anon7 *)J2C_OBJECT_CALLOC(1, sizeof(CharStore_anon7));
    if (!self) return NULL;
    self->__cls = CharStore_anon7_CLSID;
    self->j2c_outer = j2c_outer;
    CharStore_anon7___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t CharStore_anon7_compare(CharStore_anon7 *self, CatalogEntry * a, CatalogEntry * b) {
    return (a->id - b->id);
}

