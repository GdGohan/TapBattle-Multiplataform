/* j2c v4: CharStore_anon7 (de CharStore.java) */
#ifndef J2C_CHARSTORE_ANON7_H
#define J2C_CHARSTORE_ANON7_H

typedef struct CharStore_anon7 {
    int32_t __cls;
    CharStore *j2c_outer;
} CharStore_anon7;


void CharStore_anon7___init(CharStore_anon7 *self);
CharStore_anon7 *CharStore_anon7_new(CharStore *j2c_outer);
int32_t CharStore_anon7_compare(CharStore_anon7 *self, CatalogEntry * a, CatalogEntry * b);
#endif
