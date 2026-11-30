/* j2c v4: CharStore_anon8 (de CharStore.java) */
#ifndef J2C_CHARSTORE_ANON8_H
#define J2C_CHARSTORE_ANON8_H

typedef struct CharStore_anon8 {
    int32_t __cls;
    CharStore *j2c_outer;
} CharStore_anon8;


void CharStore_anon8___init(CharStore_anon8 *self);
CharStore_anon8 *CharStore_anon8_new(CharStore *j2c_outer);
int32_t CharStore_anon8_compare(CharStore_anon8 *self, CatalogEntry * a, CatalogEntry * b);
#endif
