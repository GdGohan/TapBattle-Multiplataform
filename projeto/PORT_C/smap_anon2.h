/* j2c v4: smap_anon2 (de smap.java) */
#ifndef J2C_SMAP_ANON2_H
#define J2C_SMAP_ANON2_H

typedef struct smap_anon2 {
    int32_t __cls;
    smap *j2c_outer;
} smap_anon2;


void smap_anon2___init(smap_anon2 *self);
smap_anon2 *smap_anon2_new(smap *j2c_outer);
void smap_anon2_onClick(smap_anon2 *self, View * view);
#endif
