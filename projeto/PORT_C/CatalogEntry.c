/* j2c v4: CatalogEntry */
#include "j2c_all.h"

void CatalogEntry___init(CatalogEntry *self) {
    if (!self) return;
}

CatalogEntry *CatalogEntry_new(void) {
    CatalogEntry *self = (CatalogEntry *)J2C_OBJECT_CALLOC(1, sizeof(CatalogEntry));
    if (!self) return NULL;
    self->__cls = CatalogEntry_CLSID;
    CatalogEntry___init(self);
    return self;
}

