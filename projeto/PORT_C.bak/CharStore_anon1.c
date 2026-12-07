/* j2c v4: CharStore_anon1 */
#include "j2c_all.h"

void CharStore_anon1___init(CharStore_anon1 *self) {
    if (!self) return;
}

CharStore_anon1 *CharStore_anon1_new(CharStore *j2c_outer) {
    CharStore_anon1 *self = (CharStore_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(CharStore_anon1));
    if (!self) return NULL;
    self->__cls = CharStore_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    CharStore_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t CharStore_anon1_compare(CharStore_anon1 *self, CatalogEntry * a, CatalogEntry * b) {
    return (a->id - b->id);
}

