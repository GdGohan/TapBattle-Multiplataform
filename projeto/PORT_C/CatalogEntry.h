/* j2c v4: CatalogEntry (de CharStore.java) */
#ifndef J2C_CATALOGENTRY_H
#define J2C_CATALOGENTRY_H

typedef struct CatalogEntry {
    int32_t __cls;
    int32_t id;
    const char * name;
    bool unlocked;
    Bitmap * icon;
    const char * description;
    double price;
    bool isCard;
} CatalogEntry;


void CatalogEntry___init(CatalogEntry *self);
CatalogEntry *CatalogEntry_new(void);
#endif
