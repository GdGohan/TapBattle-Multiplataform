/* j2c v4: CharStore_anon2 (de CharStore.java) */
#ifndef J2C_CHARSTORE_ANON2_H
#define J2C_CHARSTORE_ANON2_H

typedef struct CharStore_anon2 {
    int32_t __cls;
    CharStore *j2c_outer;
} CharStore_anon2;


void CharStore_anon2___init(CharStore_anon2 *self);
CharStore_anon2 *CharStore_anon2_new(CharStore *j2c_outer);
int32_t CharStore_anon2_compare(CharStore_anon2 *self, CatalogEntry * a, CatalogEntry * b);
#endif
