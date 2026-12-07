/* j2c v4: CharStore_anon1 (de CharStore.java) */
#ifndef J2C_CHARSTORE_ANON1_H
#define J2C_CHARSTORE_ANON1_H

typedef struct CharStore_anon1 {
    int32_t __cls;
    CharStore *j2c_outer;
} CharStore_anon1;


void CharStore_anon1___init(CharStore_anon1 *self);
CharStore_anon1 *CharStore_anon1_new(CharStore *j2c_outer);
int32_t CharStore_anon1_compare(CharStore_anon1 *self, CatalogEntry * a, CatalogEntry * b);
#endif
